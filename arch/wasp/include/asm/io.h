/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_WASP_IO_H
#define _ASM_WASP_IO_H

static inline void __iomem *ioremap(phys_addr_t offset, size_t size)
{
	__builtin_trap();
}

static inline void iounmap(void __iomem *addr)
{
	__builtin_trap();
}

#include <asm-generic/io.h>

#endif /* _ASM_WASP_IO_H */
