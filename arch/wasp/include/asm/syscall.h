// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_SYSCALL_H
#define _ASM_WASP_SYSCALL_H

#include <asm/unistd.h>
#include <linux/sched.h>

#define NR_syscalls (__NR_syscalls)

typedef long (*wasp_syscall_fn_t)(const struct pt_regs *);

static inline long syscall_get_nr(struct task_struct *task,
				  struct pt_regs *regs)
{
	return regs->sys_call.nr;
}

static inline int syscall_get_arch(struct task_struct *task)
{
	__builtin_trap();
	return 0;
}

static inline void syscall_get_arguments(struct task_struct *task,
					 struct pt_regs *regs,
					 unsigned long *args)
{
	__builtin_trap();
}

static inline void syscall_set_return_value(struct task_struct *task,
					    struct pt_regs *regs, int error,
					    long val)
{
	regs->sys_call.ret = error ? error : val;
}

static inline long syscall_get_return_value(struct task_struct *task,
					    struct pt_regs *regs)
{
	return regs->sys_call.ret;
}

static inline void syscall_rollback(struct task_struct *task,
				    struct pt_regs *regs)
{
	__builtin_trap();
}

static inline bool arch_syscall_is_vdso_sigreturn(struct pt_regs *regs)
{
	__builtin_trap();
}

#endif /* _ASM_WASP_SYSCALL_H */
