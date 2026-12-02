#include "arch/x86/imr.h"
#include "arch/x86/io.h"

uint8_t read_imr(void) {
    return read_port(0x21);
}

void mask_irq(uint8_t irq) {
    uint8_t imr = read_imr();
    imr |= (1 << irq);
    write_port(0x21, imr);
}

void unmask_irq(uint8_t irq) {
    uint8_t imr = read_imr();
    imr &= ~(1 << irq);
    write_port(0x21, imr);
}