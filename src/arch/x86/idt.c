#include "arch/x86/idt.h"

__attribute__((aligned(0x10)))

static idt_entry_t idt[256];
static idtr_t idtr;

void idt_init(void) {
    idtr.base = (uint32_t)&idt[0];
    idtr.limit = sizeof(idt) - 1;
    
    for(int i = 0; i < 32; ++i) {
        idt_set_descriptor(i, isr_stub_table[i], 0x8E);
    }

    __asm__ volatile ("lidt %0" : :  "m"(idtr));
}

void idt_set_descriptor (uint8_t vector, uint32_t address, uint8_t flag) {
    idt_entry_t *idt_entry = &idt[vector];

    idt_entry->isr_low = address & 0xFFFF;
    idt_entry->kernel_cs = 0x08;
    idt_entry->reversed = 0x00;
    idt_entry->attributes = flag;
    idt_entry->isr_high = (address >> 16) & 0xFFFF;
}
