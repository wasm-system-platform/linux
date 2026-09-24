// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_SYSCALL_WRAPPER_H
#define _ASM_WASP_SYSCALL_WRAPPER_H

#include <asm/ptrace.h>

#define SC_WASP_REGS_TO_ARGS(x, ...)                                        \
	__MAP(x, __SC_ARGS, , regs->sys_call.arg0, , regs->sys_call.arg1, , \
	      regs->sys_call.arg2, , regs->sys_call.arg3, ,                 \
	      regs->sys_call.arg4, , regs->sys_call.arg5)

#define __SYSCALL_DEFINEx(x, name, ...)                                      \
	asmlinkage long wasp_sys##name(const struct pt_regs *regs);          \
	ALLOW_ERROR_INJECTION(wasp_sys##name, ERRNO);                        \
	static long __se_sys##name(__MAP(x, __SC_LONG, __VA_ARGS__));        \
	static inline long __do_sys##name(__MAP(x, __SC_DECL, __VA_ARGS__)); \
	asmlinkage long wasp_sys##name(const struct pt_regs *regs)           \
	{                                                                    \
		return __se_sys##name(SC_WASP_REGS_TO_ARGS(x, __VA_ARGS__)); \
	}                                                                    \
	static long __se_sys##name(__MAP(x, __SC_LONG, __VA_ARGS__))         \
	{                                                                    \
		long ret = __do_sys##name(__MAP(x, __SC_CAST, __VA_ARGS__)); \
		__MAP(x, __SC_TEST, __VA_ARGS__);                            \
		__PROTECT(x, ret, __MAP(x, __SC_ARGS, __VA_ARGS__));         \
		return ret;                                                  \
	}                                                                    \
	static inline long __do_sys##name(__MAP(x, __SC_DECL, __VA_ARGS__))

#define SYSCALL_DEFINE0(sname)                                            \
	SYSCALL_METADATA(_##sname, 0);                                    \
	asmlinkage long wasp_sys_##sname(const struct pt_regs *__unused); \
	ALLOW_ERROR_INJECTION(wasp_sys_##sname, ERRNO);                   \
	asmlinkage long wasp_sys_##sname(const struct pt_regs *__unused)

#define COND_SYSCALL(name) cond_syscall(wasp_sys_##name)

#define SYS_NI(name) SYSCALL_ALIAS(wasp_sys_##name, sys_ni_posix_timers)

#endif /* _ASM_WASP_SYSCALL_WRAPPER_H */
