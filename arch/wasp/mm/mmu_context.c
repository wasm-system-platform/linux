#include <asm/mmu_context.h>

int wasp_mmu_create_table(int *tid)
	__attribute__((import_module("mmu"), import_name("create_table")));

int wasp_mmu_destroy_table(int tid)
	__attribute__((import_module("mmu"), import_name("destroy_table")));

int wasp_mmu_switch_table(int tid)
	__attribute__((import_module("mmu"), import_name("switch_table")));

struct mm_struct *wasp_active_mm;

int init_new_context(struct task_struct *tsk, struct mm_struct *mm)
{
	int tid;

	if (wasp_mmu_create_table(&tid) != 0)
		BUG();

	mm->context.tid = tid;

	return 0;
}

void destroy_context(struct mm_struct *mm)
{
	/*
	if (mm->context.tid == init_mm.context.tid)
		return;

	
	if (wasp_mmu_destroy_table(mm->context.tid) != 0)
		BUG();
	*/

	mm->context.tid = -1;
}

static void do_switch_mm(struct mm_struct *mm)
{
	unsigned long flags = arch_local_irq_save();

	if (wasp_mmu_switch_table(mm->context.tid) != 0)
		BUG();

	wasp_active_mm = mm;

	arch_local_irq_restore(flags);
}

void switch_mm(struct mm_struct *prev, struct mm_struct *next,
	       struct task_struct *tsk)
{
	do_switch_mm(next);
}

void activate_mm(struct mm_struct *prev, struct mm_struct *next)
{
	do_switch_mm(next);
}
