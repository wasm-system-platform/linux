// SPDX-License-Identifier: GPL-2.0-only
#include <asm/irq.h>
#include <asm/irqflags.h>
#include <linux/init.h>
#include <linux/irq.h>
#include <linux/irqdesc.h>

bool wasp_irq_disable(void)
	__attribute__((import_module("interrupt"), import_name("disable")));

bool wasp_irq_enable(void)
	__attribute__((import_module("interrupt"), import_name("enable")));

bool wasp_irq_is_enabled(void)
	__attribute__((import_module("interrupt"), import_name("is_enabled")));

unsigned long arch_local_save_flags(void)
{
	return wasp_irq_is_enabled() ? 1UL : 0UL;
}

void arch_local_irq_disable(void)
{
	wasp_irq_disable();
}

unsigned long arch_local_irq_save(void)
{
	return wasp_irq_disable() ? 1UL : 0UL;
}

void arch_local_irq_enable(void)
{
	wasp_irq_enable();
}

bool arch_irqs_disabled(void)
{
	return !wasp_irq_is_enabled();
}

static void wasp_irq_mask(struct irq_data *d)
{
	/* Nothing to do for now. */
}

static void wasp_irq_unmask(struct irq_data *d)
{
	/* Nothing to do for now. */
}

static void wasp_irq_ack(struct irq_data *d)
{
	/* Nothing to do for now. */
}

static struct irq_chip wasp_irq_chip = {
	.name = "WASP",
	.irq_ack = wasp_irq_ack,
	.irq_mask = wasp_irq_mask,
	.irq_unmask = wasp_irq_unmask,
};

void init_IRQ(void)
{
#ifdef CONFIG_SPARSE_IRQ
	__builtin_trap();
#endif

	for (int i = 0; i < NR_IRQS; i++) {
		irq_set_chip_and_handler(i, &wasp_irq_chip, handle_simple_irq);
		irq_clear_status_flags(i, IRQ_NOREQUEST);
		irq_set_status_flags(i, IRQ_NOPROBE);
	}

	pr_info("WASP: initialized %d IRQs\n", NR_IRQS);
}
