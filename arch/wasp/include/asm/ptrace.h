// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_PTRACE_H
#define _ASM_WASP_PTRACE_H

#include <uapi/asm/ptrace.h>
#include <linux/types.h>
#include <linux/limits.h>

#define WASP_KERNEL_PID U32_MAX

enum pt_entry_type {
	HW_ENTRY_IRQ,
	HW_ENTRY_SYSCALL,
	HW_ENTRY_PAGEFAULT,
	HW_ENTRY_CLONE,
};

struct pt_regs {
	enum pt_entry_type type;

	u32 entry_pid;
	unsigned long execve_sp;

	union {
		/* IRQ */
		struct {
			unsigned int vec;
		} irq;

		/* Syscall */
		struct {
			long nr;
			long arg0;
			long arg1;
			long arg2;
			long arg3;
			long arg4;
			long arg5;
			long ret;
		} sys_call;

		/* Page fault */
		struct {
			unsigned long addr;
			bool is_write;
		} page_fault;

		/* Clone */
		struct {
			int pid;
		} clone;
	};
};

static inline int user_mode(const struct pt_regs *regs)
{
	if (!regs)
		return 0;

	return regs->entry_pid != WASP_KERNEL_PID;
}

static inline unsigned long instruction_pointer(const struct pt_regs *regs)
{
	return 0;
}

/* Helpers for working with the user stack pointer */

static inline unsigned long user_stack_pointer(struct pt_regs *regs)
{
	__builtin_trap();
	return 0;
}

static inline void user_stack_pointer_set(struct pt_regs *regs,
					  unsigned long val)
{
	__builtin_trap();
}

#endif /* _ASM_WASP_PTRACE_H */
