#ifndef INCLUDE_ARCH_X86_VIRTUAL_MEMORY_H
#define INCLUDE_ARCH_X86_VIRTUAL_MEMORY_H

#include <stdbool.h>
#include <stdint.h>

#define PAGE_ENTRIES 1024u
#define PAGE_SIZE 4096u
#define PAGE_PRESENT 0x001u
#define PAGE_WRITABLE 0x002u
#define PAGE_USER 0x004u
#define PAGE_FRAME_MASK 0xFFFFF000u
#define PAGE_TABLES_INITIAL_COUNT 4u
#define PAGE_IDENTITY_MAP_LIMIT \
    (PAGE_TABLES_INITIAL_COUNT * PAGE_ENTRIES * PAGE_SIZE)
#define VM_ALLOCATOR_START PAGE_IDENTITY_MAP_LIMIT
#define VM_ALLOCATOR_END 0x40000000u
#define VM_ALLOCATOR_PAGE_COUNT \
    ((VM_ALLOCATOR_END - VM_ALLOCATOR_START) / PAGE_SIZE)

typedef struct __attribute__((aligned(4096))) {
    uint32_t entries[PAGE_ENTRIES];
} page_directory_t;

typedef struct __attribute__((aligned(4096))) {
    uint32_t entries[PAGE_ENTRIES];
} page_table_t;

extern page_directory_t page_directory;
extern page_table_t page_tables[PAGE_TABLES_INITIAL_COUNT];

void paging_init(void);
void paging_load_directory(uint32_t directory_address);
uint32_t paging_get_physical_address(uint32_t virtual_address);
void paging_enable(void);
bool paging_map_page(
    uint32_t virtual_address,
    uint32_t physical_address,
    uint32_t flags
);
bool paging_unmap_page(
    uint32_t virtual_address,
    uint32_t *physical_address_out
);
bool paging_protect_page(uint32_t virtual_address, uint32_t flags);
void paging_invalidate_page(uint32_t virtual_address);
uint32_t vm_allocate_pages(uint32_t page_count, uint32_t flags);
bool vm_free_pages(uint32_t virtual_address, uint32_t page_count);

#endif