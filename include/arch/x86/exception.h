#ifndef INCLUDE_ARCH_X86_EXCEPTION_H
#define INCLUDE_ARCH_X86_EXCEPTION_H

#include <stdint.h>
#include "kernel/logger.h"

#define USER_BOUNDARY_CODE_WRITE 0x01u
#define USER_BOUNDARY_KERNEL_READ 0x02u

void exception_handler(
    uint32_t vector,
    uint32_t error_code,
    uint32_t *saved_eip
);
void exception_reset_user_boundary_faults(void);
uint32_t exception_user_boundary_faults(void);

static const char *exception_names[32] = {
    "Divide Error",
    "Debug",
    "Non-Maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "BOUND Range Exceeded",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection Fault",
    "Page Fault",
    "Reserved",
    "x87 Floating-Point Exception",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Control Protection Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Hypervisor Injection Exception",
    "VMM Communication Exception",
    "Security Exception",
    "Reserved"
};

#endif