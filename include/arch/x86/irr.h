#ifndef INCLUDE_ARCH_X86_IRR_H
#define INCLUDE_ARCH_X86_IRR_H

#include <stdint.h>

uint8_t read_master_irr(void);
uint8_t read_slave_irr(void);

#endif