#include <linux/memblock.h>
#include <linux/mm.h>

pgd_t swapper_pg_dir[PTRS_PER_PGD] __aligned(PAGE_SIZE);
char empty_zero_page[PAGE_SIZE];

static phys_addr_t wasp_mem_base;
static phys_addr_t wasp_mem_size;

unsigned long wasp_kernel_tid;

int wasp_mmu_active_table(void)
	__attribute__((import_module("mmu"), import_name("active_table")));

static void __init wasp_grow_heap_memory(void)
{
	unsigned long old_pages;
	unsigned long grown = 0;

	for (;;) {
		old_pages = __builtin_wasm_memory_grow(0, 1);
		if (old_pages == (unsigned long)-1)
			break;

		if (grown == 0)
			wasp_mem_base = old_pages * PAGE_SIZE;

		grown++;
	}

	wasp_mem_size = grown * PAGE_SIZE;

	if (!wasp_mem_size)
		__builtin_trap();

	memblock_add(wasp_mem_base, wasp_mem_size);
	memblock_set_current_limit(wasp_mem_base + wasp_mem_size);
}

static void __init wasp_init_pfns(void)
{
	phys_addr_t start = wasp_mem_base;
	phys_addr_t end = wasp_mem_base + wasp_mem_size;

	min_low_pfn = PFN_UP(start);
	max_low_pfn = PFN_DOWN(end);
	max_pfn = max_low_pfn;
}

static void __init wasp_mmu_init(void)
{
	wasp_kernel_tid = wasp_mmu_active_table();
	init_mm.context.tid = wasp_kernel_tid;
}

void paging_init(void)
{
	memblock_set_bottom_up(true);

	wasp_grow_heap_memory();
	wasp_init_pfns();
	wasp_mmu_init();

	unsigned long max_zone_pfn[MAX_NR_ZONES] = { 0 };
	max_zone_pfn[ZONE_NORMAL] = max_low_pfn;

	free_area_init(max_zone_pfn);
}
