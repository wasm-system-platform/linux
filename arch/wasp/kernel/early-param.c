// SPDX-License-Identifier: GPL-2.0-only

#include <linux/init.h>

#define WASP_DECL_EARLY_PARAM_FUNC(fn) \
	extern int __wasp_early_param_##fn(char *) __attribute__((weak))

#define WASP_DECL_EARLY_PARAM(pstr, fn)                             \
	{                                                           \
		.str = pstr, .setup_func = __wasp_early_param_##fn, \
		.early = 0,                                         \
	}

WASP_DECL_EARLY_PARAM_FUNC(console_setup);
WASP_DECL_EARLY_PARAM_FUNC(init_setup);
WASP_DECL_EARLY_PARAM_FUNC(readonly);
WASP_DECL_EARLY_PARAM_FUNC(readwrite);
WASP_DECL_EARLY_PARAM_FUNC(root_dev_setup);
WASP_DECL_EARLY_PARAM_FUNC(rootwait_setup);

const struct obs_kernel_param __setup_start[6] = {
	WASP_DECL_EARLY_PARAM("console=", console_setup),
	WASP_DECL_EARLY_PARAM("init=", init_setup),
	WASP_DECL_EARLY_PARAM("ro", readonly),
	WASP_DECL_EARLY_PARAM("rw", readwrite),
	WASP_DECL_EARLY_PARAM("rootwait", rootwait_setup),
	WASP_DECL_EARLY_PARAM("root=", root_dev_setup),
};

__asm__(".global __setup_end\n"
	".set __setup_end, __setup_start + 12*6\n");

static_assert(sizeof(struct obs_kernel_param) == 12);
