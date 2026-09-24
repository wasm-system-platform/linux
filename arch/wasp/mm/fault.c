#include <asm/mmu_context.h>
#include <asm/pgtable.h>
#include <linux/mm.h>

static void user_fault(struct pt_regs *regs, unsigned long fault_addr,
		       bool is_write)
{
	struct mm_struct *mm = current->mm;
	struct vm_area_struct *vma;
	vm_fault_t fault;
	unsigned int flags = FAULT_FLAG_USER;
	int sig = SIGSEGV;
	int code = SEGV_MAPERR;

	BUG_ON(!mm);

	if (is_write)
		flags |= FAULT_FLAG_WRITE;

	mmap_read_lock(mm);

	vma = find_vma(mm, fault_addr);
	if (!vma || fault_addr < vma->vm_start) {
		code = SEGV_MAPERR;
		goto bad_fault;
	}

	if (is_write && !(vma->vm_flags & VM_WRITE)) {
		code = SEGV_ACCERR;
		goto bad_fault;
	}

	if (!is_write && !(vma->vm_flags & (VM_READ | VM_EXEC))) {
		code = SEGV_ACCERR;
		goto bad_fault;
	}

	fault = handle_mm_fault(vma, fault_addr, flags, regs);

	if (fault & VM_FAULT_ERROR) {
		if (fault & VM_FAULT_OOM) {
			mmap_read_unlock(mm);
			pagefault_out_of_memory();
			return;
		} else if (fault & VM_FAULT_SIGBUS) {
			sig = SIGBUS;
			code = BUS_ADRERR;
		} else {
			sig = SIGSEGV;
			code = SEGV_MAPERR;
		}

		goto bad_fault;
	}

	mmap_read_unlock(mm);

	return;

bad_fault:
	mmap_read_unlock(mm);

	pr_err("page_fault_handler: killing pid=%d addr=0x%lx write=%d\n",
	       current->thread.wasp_pid, fault_addr, is_write);

	if (sig == SIGBUS)
		force_sig_fault(sig, code, (void __user *)fault_addr);
	else if (sig == SIGSEGV)
		force_sig_fault(SIGSEGV, code, (void __user *)fault_addr);
}

static pte_t *lookup_pte_from_pgd_entry(pgd_t *pgdp, unsigned long addr)
{
	p4d_t *p4dp;
	pud_t *pudp;
	pmd_t *pmdp;

	p4dp = p4d_offset(pgdp, addr);
	if (p4d_none(*p4dp) || p4d_bad(*p4dp))
		return NULL;

	pudp = pud_offset(p4dp, addr);
	if (pud_none(*pudp) || pud_bad(*pudp))
		return NULL;

	pmdp = pmd_offset(pudp, addr);
	if (pmd_none(*pmdp) || pmd_bad(*pmdp))
		return NULL;

	return pte_offset_kernel(pmdp, addr);
}

static inline void vmalloc_fault(unsigned long fault_addr, bool is_write)
{
	pgd_t *pgdp, *pgdp_k;
	pte_t pte, *ptep_k;
	unsigned long vaddr;
	unsigned long paddr;
	int prot;

	vaddr = fault_addr & PAGE_MASK;

	BUG_ON(!wasp_active_mm);
	BUG_ON(!wasp_active_mm->pgd);

	pgdp = wasp_active_mm->pgd + pgd_index(vaddr);
	pgdp_k = init_mm.pgd + pgd_index(vaddr);

	BUG_ON(!pgd_present(*pgdp_k) || pgd_bad(*pgdp_k));

	set_pgd(pgdp, *pgdp_k);

	ptep_k = lookup_pte_from_pgd_entry(pgdp_k, vaddr);
	BUG_ON(!ptep_k);

	pte = READ_ONCE(*ptep_k);

	BUG_ON(!pte_present(pte));
	BUG_ON(is_write && !pte_write(pte));

	paddr = pte_pfn(pte) << PAGE_SHIFT;
	prot = wasp_pte_runtime_prot(pte);

	if (wasp_mmu_map_page(wasp_mmu_active_table(), vaddr, paddr, prot) != 0)
		BUG();
}

void do_page_fault(struct pt_regs *regs)
{
	unsigned long fault_addr = regs->page_fault.addr;
	bool is_write = regs->page_fault.is_write;

	if (fault_addr >= USER_ADDR_MIN && fault_addr < STACK_TOP) {
		user_fault(regs, fault_addr, is_write);
	} else if (fault_addr >= VMALLOC_START && fault_addr < VMALLOC_END) {
		vmalloc_fault(fault_addr, is_write);
	} else {
		pr_info("fault_addr: %lx\n", fault_addr);
		BUG();
	}
}
