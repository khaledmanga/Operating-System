#ifndef ARCH_X86_IO_H
#define ARCH_X86_IO_H

#include <stdint.h>

void write_port(uint16_t port, uint8_t val);
uint8_t read_port(uint16_t port);

#endif // ARCH_X86_IO_H