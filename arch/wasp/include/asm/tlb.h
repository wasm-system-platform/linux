// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_TLB_H
#define _ASM_WASP_TLB_H

#include <asm-generic/tlb.h>

static inline void __pte_free_tlb(struct mmu_gather *tlb, pgtable_t pte,
				  unsigned long addr)
{
	__free_page(pte);
}

#endif /* _ASM_WASP_TLB_H */
