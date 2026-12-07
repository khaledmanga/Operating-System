#include "arch/x86/virtual_memory.h"
#include "arch/x86/pmm.h"

page_directory_t page_directory;
page_table_t page_tables[PAGE_TABLES_INITIAL_COUNT];

static uint32_t vm_allocated_pages[(VM_ALLOCATOR_PAGE_COUNT + 31u) / 32u];

static bool paging_page_is_mapped(uint32_t virtual_address)
{
    uint32_t pd_index = (virtual_address >> 22) & 0x3FF;
    uint32_t pt_index = (virtual_address >> 12) & 0x3FF;
    uint32_t pde = page_directory.entries[pd_index];

    if (!(pde & PAGE_PRESENT)) {
        return false;
    }

    page_table_t* page_table = (page_table_t*)(pde & PAGE_FRAME_MASK);
    return (page_table->entries[pt_index] & PAGE_PRESENT) != 0;
}

static bool page_table_is_empty(const page_table_t* page_table)
{
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        if (page_table->entries[i] & PAGE_PRESENT) {
            return false;
        }
    }

    return true;
}

static bool page_table_has_user_pages(
    const page_table_t* page_table,
    uint32_t ignored_index
)
{
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        if (i != ignored_index &&
            (page_table->entries[i] & (PAGE_PRESENT | PAGE_USER)) ==
            (PAGE_PRESENT | PAGE_USER)) {
            return true;
        }
    }

    return false;
}

static bool page_table_has_supervisor_pages(
    const page_table_t* page_table,
    uint32_t ignored_index
)
{
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        uint32_t entry = page_table->entries[i];
        if (i != ignored_index &&
            (entry & PAGE_PRESENT) &&
            !(entry & PAGE_USER)) {
            return true;
        }
    }

    return false;
}

static bool vm_page_is_allocated(uint32_t page_index)
{
    uint32_t word_index = page_index / 32u;
    uint32_t bit_index = page_index % 32u;
    return (vm_allocated_pages[word_index] & (1u << bit_index)) != 0;
}

static void vm_set_page_allocated(uint32_t page_index, bool allocated)
{
    uint32_t word_index = page_index / 32u;
    uint32_t bit_index = page_index % 32u;

    if (allocated) {
        vm_allocated_pages[word_index] |= 1u << bit_index;
    } else {
        vm_allocated_pages[word_index] &= ~(1u << bit_index);
    }
}

static bool vm_address_is_managed(uint32_t virtual_address)
{
    return virtual_address >= VM_ALLOCATOR_START &&
        virtual_address < VM_ALLOCATOR_END &&
        vm_page_is_allocated(
            (virtual_address - VM_ALLOCATOR_START) / PAGE_SIZE
        );
}

void paging_init(void)
{
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
        page_directory.entries[i] = 0;
    }

    for (uint32_t table_index = 0;
         table_index < PAGE_TABLES_INITIAL_COUNT;
         table_index++) {
        page_directory.entries[table_index] =
            (uint32_t)&page_tables[table_index] |
            PAGE_PRESENT |
            PAGE_WRITABLE;

        for (uint32_t entry_index = 0; entry_index < PAGE_ENTRIES; entry_index++) {
            uint32_t physical_address =
                (table_index * PAGE_ENTRIES + entry_index) * PAGE_SIZE;

            page_tables[table_index].entries[entry_index] =
                physical_address |
                PAGE_PRESENT |
                PAGE_WRITABLE;
        }
    }

    paging_load_directory((uint32_t)&page_directory);

    paging_enable();
}

void paging_load_directory(uint32_t directory_address)
{
    __asm__ volatile(
        "mov cr3, %0"
        :
        : "r"(directory_address)
        : "memory"
    );
}

void paging_enable()
{
    __asm__ volatile(
        "mov eax, cr0;"
        "or eax, 0x80010000;"
        "mov cr0, eax"
        :
        :
        : "eax", "memory"
    );
}

uint32_t paging_get_physical_address(uint32_t virtual_address)
{
    uint32_t pd_index = (virtual_address >> 22) & 0x3FF;
    uint32_t pt_index = (virtual_address >> 12) & 0x3FF;
    uint32_t offset   = virtual_address & 0xFFF;

    uint32_t pde = page_directory.entries[pd_index];

    if (!(pde & PAGE_PRESENT)) {
        return 0;
    }

    page_table_t* page_table =
        (page_table_t*)(pde & PAGE_FRAME_MASK);

    uint32_t pte = page_table->entries[pt_index];

    if (!(pte & PAGE_PRESENT)) {
        return 0;
    }

    uint32_t physical_address =
        (pte & PAGE_FRAME_MASK) | offset;

    return physical_address;
}

bool paging_map_page(
    uint32_t virtual_address,
    uint32_t physical_address,
    uint32_t flags
)
{
    if ((virtual_address & (PAGE_SIZE - 1u)) != 0 ||
        (physical_address & (PAGE_SIZE - 1u)) != 0 ||
        (flags & ~(PAGE_PRESENT | PAGE_WRITABLE | PAGE_USER)) != 0) {
        return false;
    }

    if (vm_address_is_managed(virtual_address)) {
        return false;
    }

    uint32_t pd_index = (virtual_address >> 22) & 0x3FF;
    uint32_t pt_index = (virtual_address >> 12) & 0x3FF;

    uint32_t pde = page_directory.entries[pd_index];

    page_table_t* page_table;

    if (!(pde & PAGE_PRESENT)) {
        uint32_t table_address = pmm_allocate_page();

        if (table_address == (uint32_t)-1 ||
            table_address >= PAGE_IDENTITY_MAP_LIMIT) {
            if (table_address != (uint32_t)-1) {
                pmm_free_page(table_address);
            }
            return false;
        }

        page_table = (page_table_t*)table_address;

        for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
            page_table->entries[i] = 0;
        }

        page_directory.entries[pd_index] =
            table_address | PAGE_PRESENT | PAGE_WRITABLE;
    }
    else {
        page_table = (page_table_t*)(pde & PAGE_FRAME_MASK);
    }

    if (flags & PAGE_USER) {
        if (page_table->entries[pt_index] & PAGE_PRESENT ||
            page_table_has_supervisor_pages(page_table, PAGE_ENTRIES)) {
            return false;
        }
        page_directory.entries[pd_index] |= PAGE_USER;
    }
    else if ((pde & PAGE_USER) ||
             (page_table->entries[pt_index] & PAGE_PRESENT)) {
        return false;
    }

    page_table->entries[pt_index] =
        (physical_address & PAGE_FRAME_MASK) |
        flags |
        PAGE_PRESENT;

    paging_invalidate_page(virtual_address);
    return true;
}

static bool paging_unmap_page_internal(
    uint32_t virtual_address,
    uint32_t *physical_address_out
)
{
    if ((virtual_address & (PAGE_SIZE - 1u)) != 0) {
        return false;
    }

    uint32_t pd_index = (virtual_address >> 22) & 0x3FF;
    uint32_t pt_index = (virtual_address >> 12) & 0x3FF;
    uint32_t pde = page_directory.entries[pd_index];

    if (!(pde & PAGE_PRESENT)) {
        return false;
    }

    page_table_t* page_table = (page_table_t*)(pde & PAGE_FRAME_MASK);
    uint32_t pte = page_table->entries[pt_index];

    if (!(pte & PAGE_PRESENT)) {
        return false;
    }

    if (physical_address_out != 0) {
        *physical_address_out = pte & PAGE_FRAME_MASK;
    }

    page_table->entries[pt_index] = 0;

    if (pd_index >= PAGE_TABLES_INITIAL_COUNT &&
        page_table_is_empty(page_table)) {
        page_directory.entries[pd_index] = 0;
        paging_load_directory((uint32_t)&page_directory);
        pmm_free_page((uint32_t)page_table);
    } else {
        if (!page_table_has_user_pages(page_table, PAGE_ENTRIES)) {
            page_directory.entries[pd_index] &= ~PAGE_USER;
        }
        paging_invalidate_page(virtual_address);
    }

    return true;
}

bool paging_unmap_page(
    uint32_t virtual_address,
    uint32_t *physical_address_out
)
{
    if (vm_address_is_managed(virtual_address)) {
        return false;
    }

    return paging_unmap_page_internal(virtual_address, physical_address_out);
}

bool paging_protect_page(uint32_t virtual_address, uint32_t flags)
{
    if ((virtual_address & (PAGE_SIZE - 1u)) != 0 ||
        (flags & ~(PAGE_WRITABLE | PAGE_USER)) != 0) {
        return false;
    }

    uint32_t pd_index = (virtual_address >> 22) & 0x3FF;
    uint32_t pt_index = (virtual_address >> 12) & 0x3FF;
    uint32_t pde = page_directory.entries[pd_index];

    if (!(pde & PAGE_PRESENT)) {
        return false;
    }

    page_table_t* page_table = (page_table_t*)(pde & PAGE_FRAME_MASK);
    uint32_t pte = page_table->entries[pt_index];

    if (!(pte & PAGE_PRESENT)) {
        return false;
    }

    if ((flags & PAGE_USER) &&
        page_table_has_supervisor_pages(page_table, pt_index)) {
        return false;
    }
    if (!(flags & PAGE_USER) &&
        (pde & PAGE_USER) &&
        page_table_has_user_pages(page_table, pt_index)) {
        return false;
    }

    page_table->entries[pt_index] =
        (pte & PAGE_FRAME_MASK) |
        flags |
        PAGE_PRESENT;

    if (flags & PAGE_USER) {
        page_directory.entries[pd_index] |= PAGE_USER;
    } else if (!page_table_has_user_pages(page_table, PAGE_ENTRIES)) {
        page_directory.entries[pd_index] &= ~PAGE_USER;
    }

    paging_invalidate_page(virtual_address);
    return true;
}

uint32_t vm_allocate_pages(uint32_t page_count, uint32_t flags)
{
    if (page_count == 0 ||
        page_count > VM_ALLOCATOR_PAGE_COUNT ||
        (flags & ~(PAGE_PRESENT | PAGE_WRITABLE | PAGE_USER)) != 0) {
        return (uint32_t)-1;
    }

    uint32_t first_page = 0;
    bool found_range = false;

    for (uint32_t candidate = 0;
         candidate <= VM_ALLOCATOR_PAGE_COUNT - page_count;
         candidate++) {
        uint32_t offset;

        for (offset = 0; offset < page_count; offset++) {
            uint32_t page_index = candidate + offset;
            uint32_t virtual_address =
                VM_ALLOCATOR_START + page_index * PAGE_SIZE;

            if (vm_page_is_allocated(page_index) ||
                paging_page_is_mapped(virtual_address)) {
                break;
            }
        }

        if (offset == page_count) {
            first_page = candidate;
            found_range = true;
            break;
        }
    }

    if (!found_range) {
        return (uint32_t)-1;
    }

    uint32_t mapped_count = 0;
    for (; mapped_count < page_count; mapped_count++) {
        uint32_t physical_address = pmm_allocate_page();
        if (physical_address == (uint32_t)-1) {
            break;
        }

        uint32_t page_index = first_page + mapped_count;
        uint32_t virtual_address =
            VM_ALLOCATOR_START + page_index * PAGE_SIZE;

        if (!paging_map_page(virtual_address, physical_address, flags)) {
            pmm_free_page(physical_address);
            break;
        }

        vm_set_page_allocated(page_index, true);
    }

    if (mapped_count != page_count) {
        while (mapped_count > 0) {
            uint32_t page_index = first_page + --mapped_count;
            uint32_t virtual_address =
                VM_ALLOCATOR_START + page_index * PAGE_SIZE;
            uint32_t physical_address;

            if (paging_unmap_page_internal(
                    virtual_address,
                    &physical_address)) {
                pmm_free_page(physical_address);
            }
            vm_set_page_allocated(page_index, false);
        }
        return (uint32_t)-1;
    }

    return VM_ALLOCATOR_START + first_page * PAGE_SIZE;
}

bool vm_free_pages(uint32_t virtual_address, uint32_t page_count)
{
    if (page_count == 0 ||
        (virtual_address & (PAGE_SIZE - 1u)) != 0 ||
        virtual_address < VM_ALLOCATOR_START ||
        virtual_address >= VM_ALLOCATOR_END) {
        return false;
    }

    uint32_t first_page =
        (virtual_address - VM_ALLOCATOR_START) / PAGE_SIZE;
    if (page_count > VM_ALLOCATOR_PAGE_COUNT - first_page) {
        return false;
    }

    for (uint32_t offset = 0; offset < page_count; offset++) {
        uint32_t page_index = first_page + offset;
        uint32_t page = VM_ALLOCATOR_START + page_index * PAGE_SIZE;

        if (!vm_page_is_allocated(page_index) ||
            !paging_page_is_mapped(page)) {
            return false;
        }
    }

    for (uint32_t offset = 0; offset < page_count; offset++) {
        uint32_t page_index = first_page + offset;
        uint32_t page = VM_ALLOCATOR_START + page_index * PAGE_SIZE;
        uint32_t physical_address;

        if (!paging_unmap_page_internal(page, &physical_address)) {
            return false;
        }
        pmm_free_page(physical_address);
        vm_set_page_allocated(page_index, false);
    }

    return true;
}

void paging_invalidate_page(uint32_t virtual_address)
{
    __asm__ volatile(
        "invlpg [%0]"
        :
        : "r"(virtual_address)
        : "memory"
    );
}