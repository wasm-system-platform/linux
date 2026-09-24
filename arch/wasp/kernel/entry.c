// SPDX-License-Identifier: GPL-2.0-only
#include <asm/mmu_context.h>
#include <asm/syscall.h>

#include <linux/entry-common.h>
#include <linux/init_task.h>
#include <linux/sched/task_stack.h>
#include <linux/start_kernel.h>

int wasp_process_read_memory_cstring(int pid, void *buf, size_t addr,
				     size_t buflen)
	__attribute__((import_module("process"),
		       import_name("read_memory_cstring")));

extern const wasp_syscall_fn_t sys_call_table[__NR_syscalls];

void __attribute__((export_name("interrupt_handler")))
interrupt_handler(u32 pid, unsigned int vec)
{
	struct pt_regs regs = {};
	struct pt_regs *old_regs;
	unsigned long flags;

	flags = arch_local_irq_save();

	regs.entry_pid = pid;
	regs.type = HW_ENTRY_IRQ;
	regs.irq.vec = vec;

	old_regs = set_irq_regs(&regs);

	irq_enter();

	if ((unsigned int)vec < NR_IRQS) {
		if (generic_handle_irq((unsigned int)vec))
			BUG();
	} else {
		BUG();
	}

	irq_exit();

	set_irq_regs(old_regs);

	arch_local_irq_restore(flags);
}

long sys_call_handler(u32 pid, long nr, long arg0, long arg1, long arg2,
		      long arg3, long arg4, long arg5)
	__attribute__((export_name("sys_call_handler")))
{
	struct pt_regs *regs = current_pt_regs();
	long scno;
	long ret;

	regs->entry_pid = pid;
	regs->type = HW_ENTRY_SYSCALL;

	regs->sys_call.nr = nr;
	regs->sys_call.arg0 = arg0;
	regs->sys_call.arg1 = arg1;
	regs->sys_call.arg2 = arg2;
	regs->sys_call.arg3 = arg3;
	regs->sys_call.arg4 = arg4;
	regs->sys_call.arg5 = arg5;
	regs->sys_call.ret = -ENOSYS;

	arch_local_irq_disable();

	scno = syscall_enter_from_user_mode(regs, nr);

	/*
	if (nr == __NR_execve) {
		char buf[128];

		unsigned long filename = regs->sys_call.arg0;

		wasp_process_read_memory_cstring(pid, buf, filename, 128);

		pr_info("WASP: execve enter wasp_pid=%d filename=%s argv=0x%lx envp=0x%lx\n",
			current->thread.wasp_pid,
			buf,
			regs->sys_call.arg1,
			regs->sys_call.arg2);
	}
			*/

	//pr_info("WASP: syscall pid=%u nr=%ld\n", pid, scno);

	if (scno >= 0 && scno < NR_syscalls)
		ret = sys_call_table[scno](regs);
	else
		ret = -ENOSYS;

	syscall_set_return_value(current, regs, 0, ret);
	syscall_exit_to_user_mode(regs);

	//pr_info("WASP: syscall pid=%u ret=%ld regs=0x%lx\n", pid, syscall_get_return_value(current, regs), (unsigned long)regs);

	return syscall_get_return_value(current, regs);
}

void page_fault_handler(int pid, unsigned long fault_addr, bool is_write)
	__attribute__((export_name("page_fault_handler")))
{
	struct pt_regs *regs = {};
	//pr_info("WASP: pagefault addr=0x%lx", fault_addr);

	regs->entry_pid = pid;
	regs->type = HW_ENTRY_PAGEFAULT;
	regs->page_fault.addr = fault_addr;
	regs->page_fault.is_write = is_write;

	do_page_fault(regs);
}

extern int setup_early_printk(char *buf);

void kernel(int cpuid) __attribute__((export_name("kernel_start")))
{
	setup_early_printk(NULL);
	start_kernel();

	__builtin_trap();
}
