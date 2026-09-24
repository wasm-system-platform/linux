#include <asm/page.h>
#include <linux/printk.h>

void copy_page(void *to, void *from)
{
	__builtin_memcpy(to, from, PAGE_SIZE);
}

void copy_user_page(void *to, void *from, unsigned long u_vaddr,
		    struct page *page)
{
	copy_page(to, from);
}
