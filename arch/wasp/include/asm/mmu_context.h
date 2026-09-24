#ifndef __ASM_WASP_MMU_CONTEXT_H
#define __ASM_WASP_MMU_CONTEXT_H

#include <linux/mm.h>

/*
 * Initialize the context related info for a new mm_struct
 * instance.
 */
extern int init_new_context(struct task_struct *tsk, struct mm_struct *mm);

extern void switch_mm(struct mm_struct *prev, struct mm_struct *next,
		      struct task_struct *tsk);

static inline void enter_lazy_tlb(struct mm_struct *mm, struct task_struct *tsk)
{
}

extern void destroy_context(struct mm_struct *mm);

static inline void deactivate_mm(struct task_struct *tsk, struct mm_struct *mm)
{
	/* Nothing to do for now. */
}

static inline bool arch_vma_access_permitted(struct vm_area_struct *vma,
					     bool write, bool execute,
					     bool foreign)
{
	if (write)
		return vma->vm_flags & VM_WRITE;

	if (execute)
		return vma->vm_flags & VM_EXEC;

	return vma->vm_flags & VM_READ;
}

static inline void arch_exit_mmap(struct mm_struct *mm)
{
	/* Nothing to do for now. */
}

/* TODO: rework for smp */
extern struct mm_struct *wasp_active_mm;

extern void activate_mm(struct mm_struct *prev, struct mm_struct *next);

static inline int arch_dup_mmap(struct mm_struct *oldmm, struct mm_struct *mm)
{
	/* Nothing to do for now. */
	return 0;
}

u32 wasp_mmu_active_table(void)
	__attribute__((import_module("mmu"), import_name("active_table")));

#endif /* __ASM_WASP_MMU_CONTEXT_H */
