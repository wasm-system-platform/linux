// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_PGTABLE_H
#define _ASM_WASP_PGTABLE_H

#include <linux/mm_types.h>
#include <linux/mmzone.h>
#include <asm/page.h>

#include <asm-generic/pgtable-nopmd.h>

static inline void __pte_error(const char *file, int line, pte_t)
{
	pr_err("__pte_error: implement me!\n");
	__builtin_trap();
}

static inline void __pmd_error(const char *file, int line, pmd_t)
{
	pr_err("__pmd_error: implement me!\n");
	__builtin_trap();
}

static inline void __pgd_error(const char *file, int line, pgd_t)
{
	pr_err("__pgd_error: implement me!\n");
	__builtin_trap();
}

#define pte_ERROR(pte) __pte_error(__FILE__, __LINE__, pte)
#define pgd_ERROR(pgd) __pgd_error(__FILE__, __LINE__, pgd)

#define PGDIR_SHIFT (PAGE_SHIFT + 8)
#define PGDIR_SIZE (1UL << PGDIR_SHIFT)
#define PGDIR_MASK (~(PGDIR_SIZE - 1))

#define PTRS_PER_PGD 256
#define PTRS_PER_PTE 256

#define PFN_PTE_SHIFT PAGE_SHIFT

/*
 * Present PTE layout:
 *
 * bit  0      : present
 * bit  1      : writable
 * bit  2      : user
 * bit  3      : accessed / young
 * bit  4      : dirty
 * bits 12..31 : physical address / PFN part
 */

#define _PAGE_PRESENT (1UL << 0)
#define _PAGE_WRITE (1UL << 1)
#define _PAGE_USER (1UL << 2)
#define _PAGE_ACCESSED (1UL << 3)
#define _PAGE_DIRTY (1UL << 4)

#define _PAGE_TABLE _PAGE_PRESENT

#define PAGE_KERNEL \
	__pgprot(_PAGE_PRESENT | _PAGE_WRITE | _PAGE_ACCESSED | _PAGE_DIRTY)

extern char empty_zero_page[PAGE_SIZE];
#define ZERO_PAGE(vaddr) (virt_to_page(empty_zero_page))

static inline pte_t pfn_pte(unsigned long pfn, pgprot_t prot)
{
	return __pte((pfn << PAGE_SHIFT) | pgprot_val(prot));
}

static inline void set_pte(pte_t *ptep, pte_t pte)
{
	*ptep = pte;
}

static inline void set_pmd(pmd_t *pmdp, pmd_t pmd)
{
	*pmdp = pmd;
}

static inline unsigned long pmd_pfn(pmd_t pmd)
{
	pr_err("pmd_pfn: implement me!\n");
	__builtin_trap();
}

static inline unsigned long pmd_page_vaddr(pmd_t pmd)
{
	return pmd_val(pmd);
}

static inline struct page *pmd_page(pmd_t pmd)
{
	return virt_to_page(pmd_page_vaddr(pmd));
}

static inline int pmd_none(pmd_t pmd)
{
	return pmd_val(pmd) == 0;
}

static inline int pmd_present(pmd_t pmd)
{
	return pmd_val(pmd) != 0;
}

static inline void pmd_clear(pmd_t *pmdp)
{
	*pmdp = __pmd(0);
}

static inline int pmd_bad(pmd_t pmd)
{
	return 0;
}

static inline unsigned long pte_pfn(pte_t pte)
{
	return pte_val(pte) >> PAGE_SHIFT;
}

static inline struct page *pte_page(pte_t pte)
{
	pr_err("pte_page: implement me!\n");
	__builtin_trap();
}

static inline bool pte_present(pte_t pte)
{
	return !!(pte_val(pte) & _PAGE_PRESENT);
}

static inline bool pte_none(pte_t pte)
{
	return pte_val(pte) == 0;
}

extern void pte_clear(struct mm_struct *mm, unsigned long vaddr, pte_t *ptep);

static inline int pte_read(pte_t pte)
{
	pr_err("pte_read: implement me!\n");
	__builtin_trap();
	return 0;
}

static inline bool pte_write(pte_t pte)
{
	return !!(pte_val(pte) & _PAGE_WRITE);
}

static inline bool pte_dirty(pte_t pte)
{
	return !!(pte_val(pte) & _PAGE_DIRTY);
}

static inline int pte_young(pte_t pte)
{
	pr_err("pte_young: implement me!\n");
	__builtin_trap();
	return 0;
}

static inline pte_t pte_wrprotect(pte_t pte)
{
	return __pte(pte_val(pte) & ~_PAGE_WRITE);
}

static inline pte_t pte_mkclean(pte_t pte)
{
	return __pte(pte_val(pte) & ~_PAGE_DIRTY);
}

static inline pte_t pte_mkold(pte_t pte)
{
	return __pte(pte_val(pte) & ~_PAGE_ACCESSED);
}

static inline pte_t pte_mkwrite_novma(pte_t pte)
{
	return __pte(pte_val(pte) | _PAGE_WRITE | _PAGE_DIRTY);
}

static inline pte_t pte_mkdirty(pte_t pte)
{
	return __pte(pte_val(pte) | _PAGE_DIRTY);
}

static inline pte_t pte_mkyoung(pte_t pte)
{
	return __pte(pte_val(pte) | _PAGE_ACCESSED);
}

static inline bool pte_swp_exclusive(pte_t pte)
{
	pr_err("pte_swp_exclusive: implement me!\n");
	__builtin_trap();
	return false;
}

static inline pte_t pte_swp_mkexclusive(pte_t pte)
{
	pr_err("pte_swp_mkexclusive: implement me!\n");
	__builtin_trap();
}

static inline pte_t pte_swp_clear_exclusive(pte_t pte)
{
	pr_err("pte_swp_clear_exclusive: implement me!\n");
	__builtin_trap();
}

static inline pte_t pte_modify(pte_t pte, pgprot_t newprot)
{
	return __pte((pte_val(pte) & PAGE_MASK) |
		     (pgprot_val(newprot) & (PAGE_SIZE - 1)));
}

#define VMALLOC_START 0xf0000000UL
#define VMALLOC_END 0xffff0000UL

extern pgd_t swapper_pg_dir[PTRS_PER_PGD];
extern void paging_init(void);

static inline void update_mmu_cache(struct vm_area_struct *vma,
				    unsigned long address, pte_t *ptep)
{
	pr_err("update_mmu_cache: implement me!\n");
	__builtin_trap();
}

static inline void update_mmu_cache_range(struct vm_fault *vmf,
					  struct vm_area_struct *vma,
					  unsigned long address, pte_t *ptep,
					  unsigned int nr)
{
	/* Nothing to do. Runtime mapping is done in set_ptes(). */
}

/*
 * Non-present PTE / swap-entry layout:
 *
 * bits  0     : present, always zero
 * bit   1     : swap-entry marker
 * bits  2..6  : swap type
 * bit   7     : exclusive marker
 * bits  8..31 : swap offset
 */

#define _WASP_SWP_PRESENT_BIT 0
#define _WASP_SWP_MARKER_BIT 1
#define _WASP_SWP_TYPE_SHIFT 2
#define _WASP_SWP_TYPE_BITS 5
#define _WASP_SWP_EXCL_BIT 7
#define _WASP_SWP_OFFSET_SHIFT 8

#define _WASP_SWP_MARKER (1UL << _WASP_SWP_MARKER_BIT)
#define _WASP_SWP_TYPE_MASK ((1UL << _WASP_SWP_TYPE_BITS) - 1)
#define _WASP_SWP_EXCLUSIVE (1UL << _WASP_SWP_EXCL_BIT)

static inline unsigned long __swp_type(swp_entry_t entry)
{
	return (entry.val >> _WASP_SWP_TYPE_SHIFT) & _WASP_SWP_TYPE_MASK;
}

static inline unsigned long __swp_offset(swp_entry_t entry)
{
	return entry.val >> _WASP_SWP_OFFSET_SHIFT;
}

static inline swp_entry_t __swp_entry(unsigned long type, unsigned long offset)
{
	swp_entry_t entry;

	entry.val = _WASP_SWP_MARKER |
		    ((type & _WASP_SWP_TYPE_MASK) << _WASP_SWP_TYPE_SHIFT) |
		    (offset << _WASP_SWP_OFFSET_SHIFT);

	return entry;
}

static inline pte_t __swp_entry_to_pte(swp_entry_t entry)
{
	return __pte(entry.val);
}

static inline swp_entry_t __pte_to_swp_entry(pte_t pte)
{
	return (swp_entry_t){ pte_val(pte) };
}

extern void set_ptes(struct mm_struct *mm, unsigned long addr, pte_t *ptep,
		     pte_t pte, unsigned int nr);

#define set_ptes set_ptes

#define HAVE_ARCH_UNMAPPED_AREA

extern void do_page_fault(struct pt_regs *regs);

extern int wasp_pte_runtime_prot(pte_t pte);

int wasp_mmu_map_page(int tid, unsigned long vaddr, unsigned long paddr,
		      int prot)
	__attribute__((import_module("mmu"), import_name("map_page")));

#endif /* _ASM_WASP_PGTABLE_H */
