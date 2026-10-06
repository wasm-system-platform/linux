#include <linux/mman.h>

unsigned long arch_get_unmapped_area(struct file *filp, unsigned long addr,
				     unsigned long len, unsigned long pgoff,
				     unsigned long flags, vm_flags_t vm_flags)
{
	struct vm_unmapped_area_info info = {};

	if (len > TASK_SIZE - USER_ADDR_MIN)
		return -ENOMEM;

	if (flags & MAP_FIXED) {
		if (addr & ~PAGE_MASK)
			return -EINVAL;

		if (addr < USER_ADDR_MIN || addr > TASK_SIZE - len)
			return -ENOMEM;

		return addr;
	}

	info.flags = VM_UNMAPPED_AREA_TOPDOWN;
	info.length = len;
	info.low_limit = TASK_UNMAPPED_BASE;
	info.high_limit = TASK_SIZE;
	info.align_mask = 0;
	info.align_offset = 0;

	return vm_unmapped_area(&info);
}
