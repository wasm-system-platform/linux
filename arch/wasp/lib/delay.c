// SPDX-License-Identifier: GPL-2.0-only

#include <linux/module.h>

void __delay(unsigned long cycles)
{
	__builtin_trap();
}

void __const_udelay(unsigned long xloops)
{
	__builtin_trap();
}
