// SPDX-License-Identifier: GPL-2.0-only

#include <asm/page.h>
#include <asm/sections.h>
#include <linux/memblock.h>

static char boot_cmdline[512] =
	"root=/dev/waspblk0 ro rootwait init=/sbin/init console=ttyWASP0";

void setup_arch(char **cmdline_p)
{
	*cmdline_p = boot_cmdline;

	sections_init();
	paging_init();
}
