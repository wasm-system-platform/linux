#include <linux/ptrace.h>

long arch_ptrace(struct task_struct *child, long request, unsigned long addr,
		 unsigned long data)
{
	__builtin_trap();
}

void ptrace_disable(struct task_struct *child)
{
	__builtin_trap();
}
