#ifndef ARCH_X86_IRQ_H
#define ARCH_X86_IRQ_H

#include <stdint.h>

extern uint32_t irq_stub_table[16];

void irq_handler(uint32_t irq);
void irq_init(void);

#endif