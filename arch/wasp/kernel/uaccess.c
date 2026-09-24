#include <asm/uaccess.h>

#include <linux/mm.h>
#include <linux/sched.h>

int wasp_process_read_memory(int pid, void *buf, unsigned long addr,
			     unsigned long len)
	__attribute__((import_module("process"), import_name("read_memory")));

int wasp_process_write_memory(int pid, const void *buf, unsigned long addr,
			      unsigned long len)
	__attribute__((import_module("process"), import_name("write_memory")));

static void touch_kernel_buffer(const void *buf, unsigned long n)
{
	unsigned long addr = (unsigned long)buf;
	unsigned long end = addr + n;

	while (addr < end) {
		volatile char *p = (volatile char *)(addr & PAGE_MASK);
		char v = READ_ONCE(*p);

		WRITE_ONCE(*p, v);

		addr = (addr & PAGE_MASK) + PAGE_SIZE;
	}
}

static int prefault_user_page(unsigned long addr, bool write)
{
	struct mm_struct *mm = current->mm;
	struct vm_area_struct *vma;
	vm_fault_t fault;
	unsigned int flags = FAULT_FLAG_USER;
	int ret = 0;

	if (!mm)
		return -EFAULT;

	if (addr < USER_ADDR_MIN || addr >= TASK_SIZE)
		return -EFAULT;

	if (write)
		flags |= FAULT_FLAG_WRITE;

	mmap_read_lock(mm);

	vma = find_vma(mm, addr);
	if (!vma || addr < vma->vm_start) {
		ret = -EFAULT;
		goto out;
	}

	if (write) {
		if (!(vma->vm_flags & VM_WRITE)) {
			ret = -EFAULT;
			goto out;
		}
	} else {
		if (!(vma->vm_flags & (VM_READ | VM_EXEC))) {
			ret = -EFAULT;
			goto out;
		}
	}

	fault = handle_mm_fault(vma, addr, flags, NULL);

	if (fault & VM_FAULT_COMPLETED)
		return 0;

	if (fault & VM_FAULT_ERROR)
		ret = -EFAULT;

out:
	mmap_read_unlock(mm);
	return ret;
}

unsigned long raw_copy_from_user(void *to, const void __user *from,
				 unsigned long n)
{
	u32 pid = current->thread.wasp_pid;
	unsigned long addr = (unsigned long)from;
	char *dst = to;
	unsigned long left = n;

	while (left) {
		unsigned long chunk = PAGE_SIZE - (addr & (PAGE_SIZE - 1));
		int ret;

		if (chunk > left)
			chunk = left;

		touch_kernel_buffer(dst, n);

		ret = wasp_process_read_memory(pid, dst, addr, chunk);
		if (ret != 0 && addr >= USER_ADDR_MIN) {
			if (prefault_user_page(addr, false) == 0)
				ret = wasp_process_read_memory(pid, dst, addr,
							       chunk);
		}

		if (ret != 0) {
			pr_err("raw_copy_from_user failed: pid=%u from=0x%lx copied=(%lu of %lu)\n",
			       pid, addr, n - left, n);
			break;
		}

		addr += chunk;
		dst += chunk;
		left -= chunk;
	}

	return left;
}

unsigned long raw_copy_to_user(void __user *to, const void *from,
			       unsigned long n)
{
	u32 pid = current->thread.wasp_pid;
	unsigned long addr = (unsigned long)to;
	const char *src = from;
	unsigned long left = n;

	while (left) {
		unsigned long chunk = PAGE_SIZE - (addr & (PAGE_SIZE - 1));
		int ret;

		if (chunk > left)
			chunk = left;

		touch_kernel_buffer(src, n);

		ret = wasp_process_write_memory(pid, src, addr, chunk);
		if (ret != 0 && addr >= USER_ADDR_MIN) {
			if (prefault_user_page(addr, true) == 0)
				ret = wasp_process_write_memory(pid, src, addr,
								chunk);
		}

		if (ret != 0) {
			pr_err("raw_copy_to_user failed: pid=%u to=0x%lx copied=(%lu of %lu)\n",
			       pid, addr, n - left, n);
			break;
		}

		addr += chunk;
		src += chunk;
		left -= chunk;
	}

	return left;
}
