/* SPDX-License-Identifier: GPL-2.0 */

#ifndef _ASM_WASP_TLBFLUSH_H
#define _ASM_WASP_TLBFLUSH_H

#include <linux/mm_types.h>

/*
 * TLB flushing:
 *
 *  - flush_tlb_all() flushes all processes TLB entries
 *  - flush_tlb_mm(mm) flushes the specified mm context TLB entries
 *  - flush_tlb_page(vma, vmaddr) flushes one page
 *  - flush_tlb_range(vma, start, end) flushes a range of pages
 *  - flush_tlb_kernel_range(start, end) flushes a range of kernel pages
 */
static inline void flush_tlb_all(void)
{
	pr_err("flush_tlb_all: implement me!\n");
	__builtin_trap();
}

static inline void flush_tlb_mm(struct mm_struct *mm)
{
	/* Nothing to do for now. */
}

static inline void flush_tlb_page(struct vm_area_struct *vma,
				  unsigned long page)
{
	/* Nothing to do for now. */
}

static inline void flush_tlb_range(struct vm_area_struct *vma,
				   unsigned long start, unsigned long end)
{
	/* Nothing to do for now. */
}

static inline void flush_tlb_kernel_range(unsigned long start,
					  unsigned long end)
{
	pr_err("flush_tlb_kernel_range: implement me!\n");
	__builtin_trap();
}

static inline void flush_tlb_one(unsigned long vaddr)
{
	pr_err("flush_tlb_one: implement me!\n");
	__builtin_trap();
}

#endif /* _ASM_WASP_TLBFLUSH_H */
