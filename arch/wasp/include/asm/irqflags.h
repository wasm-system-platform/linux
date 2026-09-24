/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _WASP_IRQFLAGS_H
#define _WASP_IRQFLAGS_H

#include <linux/types.h>

unsigned long arch_local_save_flags(void);

void arch_local_irq_disable(void);

unsigned long arch_local_irq_save(void);

void arch_local_irq_enable(void);

static inline void arch_local_irq_restore(unsigned long flags)
{
	if (flags)
		arch_local_irq_enable();
	else
		arch_local_irq_disable();
}

static inline bool arch_irqs_disabled_flags(unsigned long flags)
{
	return flags == 0;
}

bool arch_irqs_disabled(void);

#endif /* _WASP_IRQFLAGS_H */
