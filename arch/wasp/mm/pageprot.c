#include <linux/mm.h>

pgprot_t vm_get_page_prot(vm_flags_t vm_flags)
{
	unsigned long prot = _PAGE_PRESENT | _PAGE_USER | _PAGE_ACCESSED;

	if (vm_flags & VM_WRITE)
		prot |= _PAGE_WRITE | _PAGE_DIRTY;

	return __pgprot(prot);
}
