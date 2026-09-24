// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_THREAD_INFO_H
#define _ASM_WASP_THREAD_INFO_H

#include <asm/page.h>

#define THREAD_SIZE_ORDER 1
#define THREAD_SIZE (PAGE_SIZE << THREAD_SIZE_ORDER)
#define THREAD_SHIFT (PAGE_SHIFT << THREAD_SIZE_ORDER)
#define THREAD_ALIGN (THREAD_SIZE)

struct thread_info {
	unsigned long flags;
	unsigned long syscall_work;
	int preempt_count;
};

#define INIT_THREAD_INFO(task)                                   \
	{                                                        \
		.flags = 0, .preempt_count = INIT_PREEMPT_COUNT, \
	}

#define HAVE_TIF_NEED_RESCHED_LAZY

#include <asm-generic/thread_info_tif.h>

#endif /* _ASM_WASP_THREAD_INFO_H */
