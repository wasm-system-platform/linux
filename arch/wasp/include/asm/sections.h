#ifndef _ASM_WASP_SECTIONS_H
#define _ASM_WASP_SECTIONS_H

#include <linux/types.h>

extern char _text[], _stext[], _etext[];
extern char _data[], _sdata[], _edata[];
extern char __bss_start[], __bss_stop[];
extern char __init_begin[], __init_end[];
extern char _sinittext[], _einittext[];
extern char __start_rodata[], __end_rodata[];
extern char __start_once[], __end_once[];

static inline bool init_section_contains(void *virt, size_t size)
{
	__builtin_trap();
}

static inline bool init_section_intersects(void *virt, size_t size)
{
	__builtin_trap();
}

static inline bool is_kernel_rodata(unsigned long addr)
{
	return false;
}

static inline bool is_kernel_inittext(unsigned long addr)
{
	__builtin_trap();
}

static inline bool __is_kernel_text(unsigned long addr)
{
	__builtin_trap();
}

static inline bool __is_kernel(unsigned long addr)
{
	__builtin_trap();
}

#define dereference_function_descriptor(p) ((void *)(p))

void sections_init(void);

#endif /* _ASM_WASP_SECTIONS_H */