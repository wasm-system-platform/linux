// SPDX-License-Identifier: GPL-2.0-only
#define COMPILE_OFFSETS

#include <linux/kbuild.h>
#include <asm/processor.h>

int main(void)
{
	OFFSET(THREAD_SP, thread_struct, sp);
	OFFSET(THREAD_FN, thread_struct, fn);
	OFFSET(THREAD_FN_ARG, thread_struct, fn_arg);

	return 0;
}
