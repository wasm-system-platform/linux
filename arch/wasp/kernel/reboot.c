// SPDX-License-Identifier: GPL-2.0-only

#include <linux/reboot.h>

void machine_restart(char *cmd)
{
	__builtin_trap();
}

void machine_halt(void)
{
	__builtin_trap();
}

void machine_power_off(void)
{
	__builtin_trap();
}
