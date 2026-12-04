#ifndef INCLUDE_ARCH_X86_MEMORY_MAP_H
#define INCLUDE_ARCH_X86_MEMORY_MAP_H

#include <stdint.h>

#define MEMORY_MAP_ADDRESS 0x5000u
#define MEMORY_MAP_MAX_ENTRIES 32u

typedef struct __attribute__((packed)) {
    uint64_t base;
    uint64_t length;
    uint32_t type;
    uint32_t attributes;
} memory_map_entry_t;

typedef struct __attribute__((packed)) {
    uint32_t entry_count;
    memory_map_entry_t entries[MEMORY_MAP_MAX_ENTRIES];
} memory_map_t;

#define MEMORY_MAP ((const memory_map_t *)(uintptr_t)MEMORY_MAP_ADDRESS)

#endif
