#include "arch/x86/pmm.h"

uint8_t bitmap[512];

void pmm_set_page_in_use(uint32_t page_index) {
    if (page_index >= 4096) {
        return;
    }

    uint32_t byte_index = page_index / 8;
    uint32_t bit_index = page_index % 8;

    bitmap[byte_index] |= (uint8_t)(1u << bit_index);
}

void pmm_set_page_free(uint32_t page_index) {
    if (page_index >= 4096) {
        return;
    }

    uint32_t byte_index = page_index / 8;
    uint32_t bit_index = page_index % 8;

    bitmap[byte_index] &= (uint8_t)~(1u << bit_index);
}

bool pmm_is_page_free(uint32_t page_index) {
    if (page_index >= 4096) {
        return false;
    }

    uint32_t byte_index = page_index / 8;
    uint32_t bit_index = page_index % 8;

    return (bitmap[byte_index] & (uint8_t)(1u << bit_index)) == 0;
}

// Linear search O(n) for a free page in the bitmap and return its address
uint32_t pmm_allocate_page(void) {
    for (uint32_t page = 0; page < 4096; page++) {
        if (pmm_is_page_free(page)) {
            pmm_set_page_in_use(page);
            return page * 4096u;
        }
    }
    return (uint32_t)-1;
}

void pmm_free_page(uint32_t page_address) {
    uint32_t page_index = page_address / 4096;

    pmm_set_page_free(page_index);
}

void pmm_init(void) {
    for (uint32_t i = 0; i < sizeof(bitmap); i++) {
        bitmap[i] = 0xff;
    }

    for(uint32_t i = 0; i < MEMORY_MAP->entry_count; i++) {
        const memory_map_entry_t *entry = &MEMORY_MAP->entries[i];
        if (entry->type == 1) {
            /**
            * 0x1000 --------- 0x5000
            * 0x1000 - 0x2000 (4096 bytes = 0x1000) - No Free
            * 0x2000 - 0x3000 (4096 bytes = 0x1000) - Free
            * ...
            * 0x4000 - 0x5000 (4096 bytes = 0x1000) - Free
            */
            uint64_t entry_end = entry->base + entry->length;
            if (entry_end > 4096ULL * 4096ULL) {
                entry_end = 4096ULL * 4096ULL;
            }

            uint64_t start_page = (entry->base + 4096ULL - 1) / 4096ULL;
            uint64_t end_page = entry_end / 4096ULL;

            for (uint64_t page = start_page; page < end_page && page < 4096; page++) {
                pmm_set_page_free(page);
            }
        }
    }

    // Reserve the first 1 MB because it contains firmware and boot structures.
    pmm_reverse_range(0x00000000, 0x00100000);

    uint32_t kernel_start = (uint32_t)&__kernel_start;
    uint32_t kernel_end = (uint32_t)&__kernel_end;

    pmm_reverse_range(kernel_start, kernel_end - kernel_start);
}

void pmm_reverse_range(uint64_t start, uint64_t length) {
     /**
     * 0x1000 --------- 0x5000
     * 0x1000 - 0x2000 (4096 bytes = 0x1000) - Free
     * 0x2000 - 0x3000 (4096 bytes = 0x1000) - Free
     * ...
     * 0x4000 - 0x5000 (4096 bytes = 0x1000) - Free
    */
     /**
     * 0x1000 --------- 0x5000
     * 0x1000 - 0x2000 (4096 bytes = 0x1000) - Free
     * 0x2000 - 0x3000 (4096 bytes = 0x1000) - Free
     * ...
     * 0x4000 - 0x5000 (4096 bytes = 0x1000) - Free
    */
    uint64_t end = start + length;
    uint64_t start_page = start / 4096;
    uint64_t end_page = (end + 4096 - 1) / 4096;

    for (uint64_t page = start_page; page < end_page; page++) {
       pmm_set_page_in_use(page);
    }
}