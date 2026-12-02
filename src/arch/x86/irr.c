#include "arch/x86/irr.h"
#include "arch/x86/io.h"

uint8_t read_master_irr(void) {
    write_port(0x20, 0x0A);
    return read_port(0x20);
}

uint8_t read_slave_irr(void) {
    write_port(0xA0, 0x0A);
    return read_port(0xA0);
}