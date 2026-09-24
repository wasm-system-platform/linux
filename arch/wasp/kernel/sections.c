// SPDX-License-Identifier: GPL-2.0-only

#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/firmware.h>
#include <asm/thread_info.h>

#include "../../../kernel/sched/sched.h"

// char _stext, _etext;
// char _sinittext, _einittext;

char __init_begin[];
__asm__(".global __init_end\n"
	".set __init_end, __init_begin\n");

char __start___ex_table, __stop___ex_table;

const struct module_version_attribute __start___modver[];
__asm__(".global __stop___modver\n"
	".set __stop___modver, __start___modver\n");

const char __start_notes;
__asm__(".global __stop_notes\n"
	".set __stop_notes, __start_notes\n");

// char __cpuidle_text_start[], __cpuidle_text_end[];

unsigned long
	init_stack[THREAD_SIZE / sizeof(unsigned long)] __aligned(THREAD_ALIGN);

/*
 * Scheduler
 */

char __sched_text_start[], __sched_text_end[];

extern const struct sched_class stop_sched_class;
extern const struct sched_class dl_sched_class;
extern const struct sched_class rt_sched_class;
extern const struct sched_class fair_sched_class;
extern const struct sched_class idle_sched_class;

static_assert(sizeof(struct sched_class) == 120);

struct sched_class __sched_class_highest[5];
__asm__(".global __sched_class_lowest\n"
	".set __sched_class_lowest, __sched_class_highest + 120*5\n");

static void setup_sched_sections(void)
{
	memcpy(&__sched_class_highest[0], &stop_sched_class,
	       sizeof(struct sched_class));
	memcpy(&__sched_class_highest[1], &dl_sched_class,
	       sizeof(struct sched_class));
	memcpy(&__sched_class_highest[2], &rt_sched_class,
	       sizeof(struct sched_class));
	memcpy(&__sched_class_highest[3], &fair_sched_class,
	       sizeof(struct sched_class));
	memcpy(&__sched_class_highest[4], &idle_sched_class,
	       sizeof(struct sched_class));
}

/*
 * CPU idle
 */

char __cpuidle_text_start[], __cpuidle_text_end[];

/*
 * Firmware:
 */

char __start_builtin_fw[];
__asm__(".global __end_builtin_fw\n"
	".set __end_builtin_fw, __start_builtin_fw\n");

/*
 * Text sections
 */
char _stext[];
__asm__(".global _etext\n"
	".set _etext, _stext\n");

char _sinittext[];
__asm__(".global _einittext\n"
	".set _einittext, _sinittext\n");

/*
 * Data sections
 */
char _sdata[];
__asm__(".global _edata\n"
	".set _edata, _sdata\n");

char __start_rodata[];
__asm__(".global __end_rodata\n"
	".set __end_rodata, __start_rodata\n");

/*
 * BSS sections
 */
char __bss_start[];
__asm__(".global __bss_stop\n"
	".set __bss_stop, __bss_start\n");

void sections_init(void)
{
	setup_sched_sections();
}
