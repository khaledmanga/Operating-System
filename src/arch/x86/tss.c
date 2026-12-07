
#include "arch/x86/tss.h"

static tss_entry_t tss_entry;

void tss_init(uint32_t kernel_stack)
{
    tss_entry.ss0 = 0x10;
    tss_entry.esp0 = kernel_stack;

    tss_entry.iomap_base = sizeof(tss_entry_t);
}

uint32_t tss_get_address(void)
{
    return (uint32_t)&tss_entry;
}

void tss_set_kernel_stack(uint32_t stack_top)
{
    tss_entry.esp0 = stack_top;
}