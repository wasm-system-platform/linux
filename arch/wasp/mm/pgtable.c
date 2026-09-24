#include <asm/pgtable.h>
#include <linux/pgtable.h>
#include <linux/page_table_check.h>

int wasp_mmu_unmap_page(int tid, unsigned long vaddr, unsigned long *old_paddr,
			int *old_prot)
	__attribute__((import_module("mmu"), import_name("unmap_page")));

int wasp_pte_runtime_prot(pte_t pte)
{
	return !!(pte_val(pte) & _PAGE_WRITE);
}

static inline bool wasp_runtime_mapped_addr(unsigned long addr)
{
	return (addr >= USER_ADDR_MIN && addr < TASK_SIZE) ||
	       (addr >= VMALLOC_START && addr < VMALLOC_END);
}

void set_ptes(struct mm_struct *mm, unsigned long vaddr, pte_t *ptep, pte_t pte,
	      unsigned int nr)
{
	page_table_check_ptes_set(mm, ptep, pte, nr);

	for (;;) {
		set_pte(ptep, pte);

		if (pte_present(pte) && wasp_runtime_mapped_addr(vaddr)) {
			unsigned long paddr = pte_pfn(pte) << PAGE_SHIFT;
			int prot = wasp_pte_runtime_prot(pte);

			if (wasp_mmu_map_page(mm->context.tid, vaddr, paddr,
					      prot) != 0)
				BUG();
		}

		if (--nr == 0)
			break;

		ptep++;
		vaddr += PAGE_SIZE;
		pte = pte_next_pfn(pte);
	}
}

void pte_clear(struct mm_struct *mm, unsigned long vaddr, pte_t *ptep)
{
	if (pte_present(*ptep) && vaddr >= VMALLOC_START) {
		unsigned long old_paddr;
		int old_prot;

		pr_info("pte_clear: tid=%d vaddr=0x%lx\n", mm->context.tid,
			vaddr);
		if (wasp_mmu_unmap_page(mm->context.tid, vaddr, &old_paddr,
					&old_prot) != 0)
			BUG();
	}

	set_pte(ptep, __pte(0));
}
