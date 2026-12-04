#ifndef INCLUDE_ARCH_X86_PIT_H
#define INCLUDE_ARCH_X86_PIT_H

#include <stdint.h>

void pit_init(uint32_t frequency);
void timer_handler(void);
uint32_t pit_get_ticks(void);

#endif /* INCLUDE_ARCH_X86_PIT_H */