// SPDX-License-Identifier: GPL-2.0-only
#include "asm/mmu_context.h"
#include <linux/entry-common.h>
#include <linux/init_task.h>
#include <linux/sched.h>
#include <linux/sched/task_stack.h>
#include <linux/console.h>
#include <asm/switch_to.h>
#include <generated/asm-offsets.h>

struct task_struct *wasp_current_task = &init_task;

#define __ASM_STR(x) #x
#define ASM_STR(x) __ASM_STR(x)

/**
 * \brief
 * Create WASP context.
 *
 * \param entry context entry function
 * \param param parameter with which entry is called
 * \return -1: failure; >=0: id of created context
 */
int wasp_context_create(void (*entry)(void *), void *param, u32 *cid_out)
	__attribute__((import_module("context"), import_name("create")));

int wasp_context_destroy(u32 cid)
	__attribute__((import_module("context"), import_name("destroy")));

int wasp_process_run(int pid, size_t execve_stack)
	__attribute__((import_module("process"), import_name("run")));

int wasp_process_clone(u32 pid, u32 *child_pid_out)
	__attribute__((import_module("process"), import_name("clone")));

int wasp_process_resume(int pid, int retval)
	__attribute__((import_module("process"), import_name("resume")));

int wasp_process_destroy(int pid)
	__attribute__((import_module("process"), import_name("destroy")));

/**
 * \brief
 * WASP context switch.
 *
 * \param prev pointer to previous thread's context
 * \param next pointer to next thread's context
 * \return -1: invalid context id
 */
int wasp_ctxt_switch(int next_id)
	__attribute__((import_module("context"), import_name("switch")));

extern void wasp_ctxt_kickoff(struct thread_struct *thread);

int copy_thread(struct task_struct *p, const struct kernel_clone_args *args)
{
	struct pt_regs *childregs;

	p->thread.task = p;
	p->thread.prev = NULL;

	if (unlikely(args->fn)) {
		p->thread.sp = (unsigned long)task_stack_page(p) + THREAD_SIZE -
			       sizeof(struct pt_regs);
		p->thread.sp &= ~0xfUL;

		p->thread.fn = args->fn;
		p->thread.fn_arg = args->fn_arg;

		if (wasp_context_create((void (*)(void *))wasp_ctxt_kickoff,
					&p->thread, &p->thread.wasp_cid))
			return -ENOMEM;

		return 0;
	}

	/* User fork/clone. */
	childregs = task_pt_regs(p);
	childregs->type = HW_ENTRY_CLONE;

	/* TODO: handle later */
	if (args->stack)
		BUG();

	p->thread.fn = NULL;
	p->thread.fn_arg = NULL;

	p->thread.sp = (unsigned long)task_stack_page(p) + THREAD_SIZE -
		       sizeof(struct pt_regs);
	p->thread.sp &= ~0xfUL;

	if (wasp_process_clone(current->thread.wasp_pid, &p->thread.wasp_pid) !=
	    0)
		BUG();

	if (wasp_context_create((void (*)(void *))wasp_ctxt_kickoff, &p->thread,
				&p->thread.wasp_cid) != 0)
		BUG();

	return 0;
}

void start_thread(struct pt_regs *regs, unsigned long sp,
		  unsigned long execve_sp)
{
	memset(regs, 0, sizeof(struct pt_regs));
	regs->execve_sp = execve_sp;
}

void exit_thread(struct task_struct *tsk)
{
	if (tsk->thread.wasp_pid > 0) {
		if (wasp_process_destroy(tsk->thread.wasp_pid) != 0)
			BUG();

		tsk->thread.wasp_pid = 0;
	}
}

void release_thread(struct task_struct *dead)
{
	if (dead->thread.wasp_cid) {
		if (wasp_context_destroy(dead->thread.wasp_cid) != 0)
			BUG();

		dead->thread.wasp_cid = 0;
	}
}

void flush_thread(void)
{
	/* Nothing to do for now. */
}

struct task_struct *__switch_to(struct task_struct *prev,
				struct task_struct *next)
{
	next->thread.prev = prev;
	next->thread.task = next;
	wasp_current_task = next;

	if (current->mm) {
		if (wasp_mmu_active_table() != current->mm->context.tid)
			BUG();
	}

	int next_cid = next->thread.wasp_cid;
	int (*ctxt_switch)(int) = wasp_ctxt_switch;
	int ret;

	asm volatile("global.get __stack_pointer\n"
		     "local.get %1\n"
		     "local.get %2\n"
		     "call_indirect (i32) -> (i32)\n"
		     "local.set %0\n"
		     "global.set __stack_pointer\n"
		     : "=r"(ret)
		     : "r"(next_cid), "r"(ctxt_switch)
		     : "memory");

	if (ret)
		BUG();

	return wasp_current_task->thread.prev;
}

void ret_from_fork(struct thread_struct *thread)
{
	struct pt_regs *regs;

	schedule_tail(thread->prev);

	/* Is this a kernel thread? */
	if (unlikely(thread->fn)) {
		int ret = thread->fn(thread->fn_arg);
		do_exit(ret);
	}

	regs = task_pt_regs(thread->task);

	syscall_exit_to_user_mode(regs);

	BUG_ON(regs->type != HW_ENTRY_CLONE);

	arch_local_irq_enable();
	if (wasp_process_resume(current->thread.wasp_pid, 0) != 0)
		BUG();

	BUG();

	/* TODO: get the exit code */
	do_exit(0);

	BUG();
}
