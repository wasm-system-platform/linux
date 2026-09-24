// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_CURRENT_H
#define _ASM_WASP_CURRENT_H

struct task_struct;

extern struct task_struct *wasp_current_task;

static inline struct task_struct *get_current(void)
{
	return wasp_current_task;
}

#define current get_current()

#endif /* _ASM_WASP_CURRENT_H */
