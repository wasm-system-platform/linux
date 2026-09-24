// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_PROCESSOR_H
#define _ASM_WASP_PROCESSOR_H

#include <asm/ptrace.h>

struct thread_struct {
	u32 wasp_cid;
	u32 wasp_pid;

	unsigned long sp;

	int (*fn)(void *);
	void *fn_arg;

	struct task_struct *task;
	struct task_struct *prev;
};

#define INIT_THREAD \
	{           \
	}

/* Do necessary setup to start up a newly executed thread.  */
extern void start_thread(struct pt_regs *regs, unsigned long sp,
			 unsigned long execve_sp);

struct task_struct;
static inline unsigned long __get_wchan(struct task_struct *p)
{
	__builtin_trap();
	return 0;
}

#define cpu_relax() barrier()

#define USER_ADDR_MIN 0x80000000UL

#define TASK_UNMAPPED_BASE USER_ADDR_MIN
#define TASK_SIZE 0xf0000000UL

#define STACK_TOP_MAX TASK_SIZE
#define STACK_TOP TASK_SIZE

#define task_pt_regs(task)                                         \
	((struct pt_regs *)((unsigned long)task_stack_page(task) + \
			    THREAD_SIZE - sizeof(struct pt_regs)))

#define KSTK_EIP(task) (0)
#define KSTK_ESP(task) (0)

extern void ret_from_fork(struct thread_struct *thread);

#endif /* _ASM_WASP_PROCESSOR_H */
