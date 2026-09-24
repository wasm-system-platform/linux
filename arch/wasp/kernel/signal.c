#include <asm/mmu_context.h>
#include <linux/entry-common.h>

int wasp_process_signal(int pid, void (*handler)(int sig), int sig)
	__attribute__((import_module("process"), import_name("signal")));

static bool is_restart(long ret)
{
	switch (ret) {
	case -ERESTARTNOHAND:
	case -ERESTARTSYS:
	case -ERESTARTNOINTR:
	case -ERESTART_RESTARTBLOCK:
		return true;
	default:
		return false;
	}
}

void arch_do_signal_or_restart(struct pt_regs *regs)
{
	struct ksignal ksig;
	bool syscall = regs->type == HW_ENTRY_SYSCALL;
	long retval;
	void (*handler)(int);
	int ret;

	if (syscall)
		retval = regs->sys_call.ret;

	if (get_signal(&ksig)) {
		if (syscall && is_restart(retval)) {
			pr_info("arch_do_signal_or_restart: regs=0x%lx",
				(unsigned long)current_pt_regs());
			regs->sys_call.ret = -EINTR;
		}

		handler = (void (*)(int))ksig.ka.sa.sa_handler;

		pr_info("do_signal: pid=%d handler=%d current=%u needed=%u\n",
			current->thread.wasp_pid, (int)handler,
			wasp_mmu_active_table(), current->mm->context.tid);

		ret = wasp_process_signal(current->thread.wasp_pid, handler,
					  ksig.sig);
		if (ret)
			BUG();

		signal_setup_done(ret != 0, &ksig, 0);

		return;
	}

	BUG();
	restore_saved_sigmask();
}
