// SPDX-License-Identifier: GPL-2.0-only
#ifndef _ASM_WASP_UACCESS_H
#define _ASM_WASP_UACCESS_H

#include <asm/processor.h>
#include <asm-generic/access_ok.h>
#include <uapi/asm/errno.h>
#include <linux/compiler.h>

extern unsigned long raw_copy_from_user(void *to, const void *from,
					unsigned long n);

extern unsigned long raw_copy_to_user(void __user *to, const void *from,
				      unsigned long n);

static long clear_user(void *to, unsigned long n)
{
	__builtin_trap();
}

static inline int get_user_checked(volatile void *to, unsigned long to_len,
				   const void __user *from,
				   unsigned long from_len)
{
	if (!access_ok(from, from_len)) {
		__builtin_memset((void *)to, 0, to_len);
		return -EFAULT;
	}

	if (raw_copy_from_user((void *)to, from, from_len)) {
		__builtin_memset((void *)to, 0, to_len);
		return -EFAULT;
	}

	if (to_len > from_len)
		__builtin_memset((char *)to + from_len, 0, to_len - from_len);

	return 0;
}

#define get_user(x, ptr) \
	({ get_user_checked(&(x), sizeof(x), (ptr), sizeof(*(ptr))); })

static inline int get_user_unchecked(volatile void *to, unsigned long to_len,
				     const void __user *from,
				     unsigned long from_len)
{
	if (raw_copy_from_user((void *)to, from, from_len)) {
		__builtin_memset((void *)to, 0, to_len);
		return -EFAULT;
	}

	if (to_len > from_len)
		__builtin_memset((char *)to + from_len, 0, to_len - from_len);

	return 0;
}

#define __get_user(x, ptr) \
	({ get_user_unchecked(&(x), sizeof(x), (ptr), sizeof(*(ptr))); })

static inline int put_user_checked(void __user *to, unsigned long to_len,
				   const unsigned long long *from)
{
	if (!access_ok(to, to_len))
		__builtin_trap();

	if (raw_copy_to_user(to, (const void *)from, to_len))
		return -EFAULT;

	return 0;
}

#define put_user(x, ptr)                                            \
	({                                                          \
		unsigned long long __val = (unsigned long long)(x); \
		BUILD_BUG_ON(sizeof(*(ptr)) > sizeof(__val));       \
		put_user_checked(ptr, sizeof(*ptr), &__val);        \
	})

static inline int put_user_unchecked(void __user *to, unsigned long to_len,
				     const unsigned long long *from)
{
	if (raw_copy_to_user(to, (const void *)from, to_len))
		return -EFAULT;

	return 0;
}

#define __put_user(x, ptr)                                          \
	({                                                          \
		unsigned long long __val = (unsigned long long)(x); \
		BUILD_BUG_ON(sizeof(*(ptr)) > sizeof(__val));       \
		put_user_unchecked(ptr, sizeof(*ptr), &__val);      \
	})

#define __get_kernel_nofault(dst, src, type, label)                          \
	do {                                                                 \
		type __val;                                                  \
		__builtin_memcpy(&__val, (const void *)(src), sizeof(type)); \
		*(type *)(dst) = __val;                                      \
	} while (0)

#define __put_kernel_nofault(dst, src, type, label)                    \
	do {                                                           \
		type __val = *(const type *)(src);                     \
		__builtin_memcpy((void *)(dst), &__val, sizeof(type)); \
	} while (0)

extern long strncpy_from_user(char *dest, const char *src, long count);
extern long strnlen_user(const char *str, long n);

#include <asm/extable.h>

#endif /* _ASM_WASP_UACCESS_H */
