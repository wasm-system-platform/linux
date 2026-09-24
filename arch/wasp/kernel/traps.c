// SPDX-License-Identifier: GPL-2.0-only
#include <asm/ptrace.h>
#include <linux/kernel.h>
#include <linux/sched/debug.h>

void show_stack(struct task_struct *task, unsigned long *sp, const char *loglvl)
{
}

void show_regs(struct pt_regs *regs)
{
	if (!regs) {
		pr_info("show_regs: <null>\n");
		return;
	}

	pr_info("pt_regs: type=%d\n", regs->type);

	switch (regs->type) {
	case HW_ENTRY_IRQ:
		pr_info("  irq: vec=%d\n", regs->irq.vec);
		break;

	case HW_ENTRY_SYSCALL:
		pr_info("  syscall: nr=%lu args=%ld,%ld,%ld,%ld,%ld,%ld ret=%ld\n",
			regs->sys_call.nr, regs->sys_call.arg0,
			regs->sys_call.arg1, regs->sys_call.arg2,
			regs->sys_call.arg3, regs->sys_call.arg4,
			regs->sys_call.arg5, regs->sys_call.ret);
		break;

	case HW_ENTRY_PAGEFAULT:
		pr_info("  pagefault: addr=%lu is_write=%d\n",
			regs->page_fault.addr, regs->page_fault.is_write);
		break;

	case HW_ENTRY_CLONE:
		pr_info("  clone: pid=%d\n", regs->clone.pid);
		break;

	default:
		pr_info("  unknown pt_regs type\n");
		break;
	}
}
