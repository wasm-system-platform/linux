// SPDX-License-Identifier: GPL-2.0-only
#include <asm/errno.h>
#include <asm/syscall.h>
#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/mman.h>
#include <linux/syscalls.h>

static long wasp_sys_ni_syscall(const struct pt_regs *regs)
{
	BUG_ON(regs->type != HW_ENTRY_SYSCALL);
	return -ENOSYS;
}

static long wasp_sys_rt_sigreturn(const struct pt_regs *regs)
{
	__builtin_trap();
	return -ENOSYS;
}

static long wasp_sys_clone(const struct pt_regs *regs)
{
	unsigned long clone_flags = regs->sys_call.arg0;
	unsigned long newsp = regs->sys_call.arg1;
	int __user *parent_tidptr = (int __user *)regs->sys_call.arg2;
	unsigned long tls = regs->sys_call.arg3;
	int __user *child_tidptr = (int __user *)regs->sys_call.arg4;

	struct kernel_clone_args args = {
		.flags = clone_flags & ~CSIGNAL,
		.pidfd = parent_tidptr,
		.parent_tid = parent_tidptr,
		.child_tid = child_tidptr,
		.exit_signal = clone_flags & CSIGNAL,
		.stack = newsp,
		.tls = tls,
	};

	/* pr_info("WASP: clone flags=0x%lx newsp=0x%lx ptid=%px ctid=%px tls=0x%lx\n",
		clone_flags, newsp, parent_tidptr, child_tidptr, tls); */

	if (clone_flags & (CLONE_VM | CLONE_THREAD | CLONE_SIGHAND | CLONE_FS |
			   CLONE_FILES | CLONE_VFORK)) {
		pr_warn("WASP: unsupported clone flags=0x%lx\n", clone_flags);
		return -EINVAL;
	}

	return kernel_clone(&args);
}

static long wasp_sys_mmap2(const struct pt_regs *regs)
{
	unsigned long addr = regs->sys_call.arg0;
	unsigned long len = regs->sys_call.arg1;
	unsigned long prot = regs->sys_call.arg2;
	unsigned long flags = regs->sys_call.arg3;
	unsigned long fd = regs->sys_call.arg4;
	unsigned long pgoff = regs->sys_call.arg5;

	/* pr_info("wasp_sys_mmap2: addr=%lx len=%lx prot=%lx flags=%lx fd=%ld pgoff=%lx\n",
		addr, len, prot, flags, fd, pgoff); */

	long ret = ksys_mmap_pgoff(addr, len, prot, flags, fd, pgoff);

	// pr_info("wasp_sys_mmap2: ret=%lx\n", ret);

	return ret;
}

static long wasp_sys_clock_getres(const struct pt_regs *regs)
{
	clockid_t which_clock = (clockid_t)regs->sys_call.arg0;
	struct __kernel_timespec __user *tp =
		(struct __kernel_timespec __user *)regs->sys_call.arg1;
	struct __kernel_timespec res;

	pr_info("test");

	switch (which_clock) {
	case CLOCK_REALTIME:
	case CLOCK_MONOTONIC:
	case CLOCK_BOOTTIME:
	case CLOCK_PROCESS_CPUTIME_ID:
	case CLOCK_THREAD_CPUTIME_ID:
		break;
	default:
		return -EINVAL;
	}

	if (!tp)
		return 0;

	res.tv_sec = 0;
	res.tv_nsec = NSEC_PER_SEC / HZ;

	if (copy_to_user(tp, &res, sizeof(res)))
		return -EFAULT;

	return 0;
}

#undef __SYSCALL

#define __SYSCALL(nr, sym) asmlinkage long wasp_##sym(const struct pt_regs *);

#include <asm/unistd.h>

#undef __SYSCALL

#define __SYSCALL(nr, sym) [nr] = wasp_##sym,

const wasp_syscall_fn_t sys_call_table[__NR_syscalls] = {
	[0 ... __NR_syscalls - 1] = wasp_sys_ni_syscall,

#include <asm/unistd.h>
};

#undef __SYSCALL
