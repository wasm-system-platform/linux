// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_PAGE_H
#define _ASM_WASP_PAGE_H

#include <vdso/page.h>

struct page;

static inline void clear_page(void *paddr)
{
	__builtin_memset(paddr, 0, PAGE_SIZE);
}

static inline void clear_user_page(void *paddr, unsigned long u_vaddr,
				   struct page *page)
{
	__builtin_memset(paddr, 0, PAGE_SIZE);
}

extern void copy_page(void *to, void *from);

extern void copy_user_page(void *to, void *from, unsigned long u_vaddr,
			   struct page *page);

typedef struct {
	unsigned long pte;
} pte_t;
#define pte_val(x) ((x).pte)

typedef struct {
	unsigned long pgd;
} pgd_t;
#define pgd_val(x) ((x).pgd)

typedef struct {
	unsigned long pgprot;
} pgprot_t;
#define pgprot_val(x) ((x).pgprot)

#define __pte(x) ((pte_t){ (x) })
#define __pgd(x) ((pgd_t){ (x) })
#define __pgprot(x) ((pgprot_t){ (x) })

typedef struct page *pgtable_t;

#define PAGE_OFFSET 0UL

#define __pa(x) ((unsigned long)(x))
#define __va(x) ((void *)((unsigned long)(x)))

#define virt_to_page(kaddr) pfn_to_page(__pa(kaddr) >> PAGE_SHIFT)

static inline int virt_addr_valid(volatile void *kaddr)
{
	__builtin_trap();
	return 0;
}

#include <asm-generic/memory_model.h>
#include <asm-generic/getorder.h>

#endif /* _ASM_WASP_PAGE_H */
