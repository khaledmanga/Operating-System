#ifndef INCLUDE_KERNEL_PMM_H
#define INCLUDE_KERNEL_PMM_H

#include <stdbool.h>
#include <stdint.h>
#include "arch/x86/memory_map.h"

extern uint8_t bitmap[512];
extern uint8_t __kernel_start;
extern uint8_t __kernel_end;

void pmm_set_page_in_use(uint32_t page_index);
void pmm_set_page_free(uint32_t page_index);
bool pmm_is_page_free(uint32_t page_index);
void pmm_free_page(uint32_t page_address);
uint32_t pmm_allocate_page(void);
/**
* Connect with memory map E820 with Bitmap
*/
void pmm_init(void);
void pmm_reverse_range(uint64_t start, uint64_t length);

#endif /* INCLUDE_KERNEL_PMM_H */