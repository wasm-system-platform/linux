#include <asm/mmu_context.h>
#include <linux/entry-common.h>

int wasp_process_signal(int pid, void (*handler)(int sig), int sig)
	__attribute__((import_module("process"), import_name("signal")));

static void syscall_restart(struct pt_regs *regs, bool handler,
			    const struct k_sigaction *ka)
{
	long ret;

	if (regs->type != HW_ENTRY_SYSCALL)
		return;

	ret = regs->sys_call.ret;

	switch (ret) {
	case -ERESTARTNOHAND:
		if (handler) {
			regs->sys_call.ret = -EINTR;
			return;
		}

		BUG();

	case -ERESTARTSYS:
		if (handler && ka && !(ka->sa.sa_flags & SA_RESTART)) {
			regs->sys_call.ret = -EINTR;
			return;
		}

		BUG();

	case -ERESTARTNOINTR:
		BUG();

	case -ERESTART_RESTARTBLOCK:
		BUG();

	default:
		return;
	}
}

static void call_signal_handler(struct ksignal *ksig, struct pt_regs *regs)
{
	const struct sigaction *sa = &ksig->ka.sa;
	struct pt_regs saved_regs = *regs;
	sigset_t saved_mask = current->blocked;
	int failed = 0;

	signal_setup_done(0, ksig, 0);

	local_irq_disable();
	exit_to_user_mode();
	local_irq_enable();

	if (sa->sa_flags & SA_SIGINFO) {
		/* TODO: implemenent me */
		BUG();
	} else {
		failed = wasp_process_signal(current->thread.wasp_pid, sa->sa_handler, ksig->sig);
	}

	local_irq_disable();
	enter_from_user_mode(regs);
	local_irq_enable();

	*regs = saved_regs;
	set_current_blocked(&saved_mask);
	if (failed)
		force_sigsegv(ksig->sig);
}

void arch_do_signal_or_restart(struct pt_regs *regs)
{
	struct ksignal ksig;

	if (get_signal(&ksig)) {
		syscall_restart(regs, true, &ksig.ka);
		call_signal_handler(&ksig, regs);
		return;
	}

	syscall_restart(regs, false, NULL);
	restore_saved_sigmask();
}
