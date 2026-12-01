#ifndef INCLUDE_ARCH_X86_IDT_H
#define INCLUDE_ARCH_X86_IDT_H

#include <stdint.h>
#include "isr.h"

/*
 * CPU Exception Vectors (x86 32-bit)
 *
 * Vector 0  - Divide Error (#DE)
 * Vector 1  - Debug (#DB)
 * Vector 2  - Non-Maskable Interrupt (NMI)
 * Vector 3  - Breakpoint (#BP)
 * Vector 4  - Overflow (#OF)
 * Vector 5  - Bound Range Exceeded (#BR)
 * Vector 6  - Invalid Opcode (#UD)
 * Vector 7  - Device Not Available (#NM)
 * Vector 8  - Double Fault (#DF)
 * Vector 9  - Coprocessor Segment Overrun (Reserved)
 * Vector 10 - Invalid TSS (#TS)
 * Vector 11 - Segment Not Present (#NP)
 * Vector 12 - Stack-Segment Fault (#SS)
 * Vector 13 - General Protection Fault (#GP)
 * Vector 14 - Page Fault (#PF)
 * Vector 15 - Reserved
 * Vector 16 - x87 Floating-Point Exception (#MF)
 * Vector 17 - Alignment Check (#AC)
 * Vector 18 - Machine Check (#MC)
 * Vector 19 - SIMD Floating-Point Exception (#XM)
 * Vector 20 - Virtualization Exception (#VE)
 * Vector 21 - Control Protection Exception (#CP)
 * Vector 22 - Reserved
 * Vector 23 - Reserved
 * Vector 24 - Reserved
 * Vector 25 - Reserved
 * Vector 26 - Reserved
 * Vector 27 - Reserved
 * Vector 28 - Hypervisor Injection Exception (#HV)
 * Vector 29 - VMM Communication Exception (#VC)
 * Vector 30 - Security Exception (#SX)
 * Vector 31 - Reserved
 */

typedef struct {
    uint16_t isr_low;
    uint16_t kernel_cs;
    uint8_t reversed;
    uint8_t attributes;
    uint16_t isr_high;
} __attribute__ ((packed)) idt_entry_t;

typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__ ((packed)) idtr_t;

void idt_init(void);
void idt_set_descriptor(uint8_t vector, uint32_t address, uint8_t flag);

#endif

