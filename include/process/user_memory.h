#ifndef INCLUDE_PROCESS_USER_MEMORY_H
#define INCLUDE_PROCESS_USER_MEMORY_H

#include <stdint.h>

/* Keep each user mapping in its own PDE beyond the kernel and VM regions. */
#define USER_CODE_VADDR  0x40000000u
#define USER_STACK_VADDR 0x40400000u

typedef struct {
    uint32_t code_physical;
    uint32_t stack_physical;
    uint32_t code_virtual;
    uint32_t stack_virtual;
} user_memory_t;

int user_memory_create(user_memory_t *memory);

#endif
