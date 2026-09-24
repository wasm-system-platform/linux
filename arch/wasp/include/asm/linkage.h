#ifndef _ASM_WASP_LINKAGE_H
#define _ASM_WASP_LINKAGE_H

struct pt_regs;

#define SYSCALL_ALIAS(alias, name)                               \
	asmlinkage long name(const struct pt_regs *regs);        \
	asmlinkage long __weak alias(const struct pt_regs *regs) \
	{                                                        \
		return name(regs);                               \
	}

#define cond_syscall(x) SYSCALL_ALIAS(x, sys_ni_syscall)

#define _THIS_IP_ 0UL

#endif /* _ASM_WASP_LINKAGE_H */
