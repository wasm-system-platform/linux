// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_ENTRY_COMMON_H
#define _ASM_WASP_ENTRY_COMMON_H

#include <linux/sched.h>

static inline bool on_thread_stack(void)
{
	__builtin_trap();
}

static inline bool regs_irqs_disabled(struct pt_regs *regs)
{
	__builtin_trap();
}

#endif /* _ASM_WASP_ENTRY_COMMON_H */
