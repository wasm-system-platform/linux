#include <linux/mm.h>
#include <linux/mman.h>
#include <linux/binfmts.h>
#include <linux/fs.h>
#include <linux/sched/task_stack.h>

int wasp_process_run(int pid, size_t execve_stack)
	__attribute__((import_module("process"), import_name("run")));

int wasp_process_load(void *binary, size_t binary_size, u32 *pid_out)
	__attribute__((import_module("process"), import_name("load")));

static int put_ulong(unsigned long addr, unsigned long val)
{
	return put_user(val, (unsigned long __user *)addr);
}

static int setup_user_stack(struct linux_binprm *bprm, unsigned long *sp_out)
{
	struct mm_struct *mm = current->mm;
	unsigned long strings;
	unsigned long sp;
	unsigned long argv;
	unsigned long envp;
	unsigned long auxv;
	unsigned long p;
	unsigned long s;
	int i;
	long len;
	int ret;

	ret = setup_arg_pages(bprm, STACK_TOP, EXSTACK_DISABLE_X);
	if (ret)
		return ret;

	strings = bprm->p;

	sp = strings;
	sp &= ~15UL;

	sp -= 2 * sizeof(unsigned long);
	auxv = sp;

	sp -= (bprm->envc + 1) * sizeof(unsigned long);
	envp = sp;

	sp -= (bprm->argc + 1) * sizeof(unsigned long);
	argv = sp;

	sp -= sizeof(unsigned long);

	if (sp < USER_ADDR_MIN)
		return -E2BIG;

	if (put_ulong(sp, bprm->argc))
		return -EFAULT;

	/* argv[] */
	p = argv;
	s = strings;

	mm->arg_start = s;

	for (i = 0; i < bprm->argc; i++) {
		if (put_ulong(p, s))
			return -EFAULT;

		p += sizeof(unsigned long);

		len = strnlen_user((const char __user *)s, MAX_ARG_STRLEN);
		if (len <= 0)
			return -EFAULT;

		s += len;
	}

	if (put_ulong(p, 0))
		return -EFAULT;

	mm->arg_end = s;

	/* envp[] */
	p = envp;
	mm->env_start = s;

	for (i = 0; i < bprm->envc; i++) {
		if (put_ulong(p, s))
			return -EFAULT;

		p += sizeof(unsigned long);

		len = strnlen_user((const char __user *)s, MAX_ARG_STRLEN);
		if (len <= 0)
			return -EFAULT;

		s += len;
	}

	if (put_ulong(p, 0))
		return -EFAULT;

	mm->env_end = s;

	if (put_ulong(auxv, AT_NULL))
		return -EFAULT;

	if (put_ulong(auxv + sizeof(unsigned long), 0))
		return -EFAULT;

	mm->start_stack = sp;
	bprm->p = sp;
	*sp_out = sp;

	return 0;
}

static int load_wasm_binary(struct linux_binprm *bprm);

static struct linux_binfmt wasm_format = {
	.module = THIS_MODULE,
	.load_binary = load_wasm_binary,
};

static int load_wasm_binary(struct linux_binprm *bprm)
{
	struct file *file = bprm->file;
	loff_t size;
	void *image;
	loff_t pos = 0;
	ssize_t n;
	int pid;
	int ret;
	unsigned long sp;

	if (memcmp(bprm->buf, "\0asm", 4) != 0)
		return -ENOEXEC;

	size = i_size_read(file_inode(file));
	if (size <= 0)
		return -ENOEXEC;

	if (size > 64 * 1024 * 1024)
		return -E2BIG;

	image = kmalloc(size, GFP_KERNEL);
	if (!image)
		return -ENOMEM;

	n = kernel_read(file, image, size, &pos);
	if (n != size) {
		kfree(image);
		return -ENOEXEC;
	}

	ret = wasp_process_load(image, size, &pid);
	kfree(image);

	if (ret != 0)
		return -ENOEXEC;

	current->thread.wasp_pid = pid;

	ret = begin_new_exec(bprm);
	if (ret)
		return ret;

	setup_new_exec(bprm);

	current->mm->start_brk = USER_ADDR_MIN;
	current->mm->brk = USER_ADDR_MIN;

	ret = setup_user_stack(bprm, &sp);
	if (ret)
		return ret;

	set_binfmt(&wasm_format);

	start_thread(task_pt_regs(current), pid, sp);

	BUG_ON(arch_irqs_disabled());
	wasp_process_run(pid, sp);

	/* TODO: handle exit (figure out how to get exit code) */
	__builtin_trap();

	return 0;
}

static int init_wasm_binfmt(void)
{
	register_binfmt(&wasm_format);
	return 0;
}

core_initcall(init_wasm_binfmt);
