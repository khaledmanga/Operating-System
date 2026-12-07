#ifndef INCLUDE_ARCH_X86_GDT_H
#define INCLUDE_ARCH_X86_GDT_H

#include <stdint.h>

#define GDT_KERNEL_CODE_SELECTOR 0x08u
#define GDT_KERNEL_DATA_SELECTOR 0x10u
#define GDT_TSS_SELECTOR         0x18u
#define GDT_USER_CODE_SELECTOR   0x23u
#define GDT_USER_DATA_SELECTOR   0x2Bu

typedef struct
{
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed)) gdt_entry_t;

typedef struct
{
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) gdt_pointer_t;

void gdt_init(void);

#endif
