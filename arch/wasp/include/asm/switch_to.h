#ifndef _ASM_WASP_SWITCH_TO_H
#define _ASM_WASP_SWITCH_TO_H

extern struct task_struct *__switch_to(struct task_struct *,
				       struct task_struct *);

#define switch_to(prev, next, last)                     \
	do {                                            \
		((last) = __switch_to((prev), (next))); \
	} while (0)

#endif /* _ASM_WASP_SWITCH_TO_H */
