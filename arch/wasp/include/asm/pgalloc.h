#ifndef _ASM_WASP_PGALLOC_H
#define _ASM_WASP_PGALLOC_H

#include <linux/mm.h>

static inline pgd_t *pgd_alloc(struct mm_struct *mm)
{
	pgd_t *pgd;
	unsigned long kernel_start;

	pgd = kzalloc(PTRS_PER_PGD * sizeof(pgd_t), GFP_KERNEL);
	if (!pgd)
		return NULL;

	kernel_start = pgd_index(VMALLOC_START);

	__builtin_memcpy(pgd + kernel_start, swapper_pg_dir + kernel_start,
			 (PTRS_PER_PGD - kernel_start) * sizeof(pgd_t));

	return pgd;
}

#define __HAVE_ARCH_PGD_FREE

static inline void pgd_free(struct mm_struct *mm, pgd_t *pgd)
{
	kfree(pgd);
}

static inline void pmd_populate(struct mm_struct *mm, pmd_t *pmd, pgtable_t pte)
{
	pte_t *ptep = (pte_t *)page_address(pte);
	*pmd = __pmd((unsigned long)ptep);
}

static inline void pmd_populate_kernel(struct mm_struct *mm, pmd_t *pmd,
				       pte_t *pte)
{
	*pmd = __pmd((unsigned long)pte);
}

/*
static inline void __pte_free_tlb(struct mmu_gather *tlb,
				  pgtable_t pte,
				  unsigned long address)
{
	__builtin_trap();
}
*/

#define __HAVE_ARCH_PTE_ALLOC_ONE_KERNEL

static inline pte_t *pte_alloc_one_kernel(struct mm_struct *mm)
{
	return kzalloc(PTRS_PER_PTE * sizeof(pte_t), GFP_KERNEL);
}

/*
static inline pgtable_t pte_alloc_one(struct mm_struct *mm)
{
        __builtin_trap();
}
*/

#include <asm-generic/pgalloc.h>

#endif /* _ASM_WASP_PGALLOC_H */
