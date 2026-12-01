#include "arch/x86/io.h"

void write_port(uint16_t port, uint8_t val) {
    __asm__ volatile(
        "MOV DX, %1\n\t"
        "MOV AL, %0\n\t"
        "OUT DX, AL"
        :
        : "a" (val), "d" (port)
    );
}

uint8_t read_port(uint16_t port) {
    uint8_t val;

    __asm__ volatile(
        "MOV DX, %1\n\t"
        "IN AL, DX"
        : "=a" (val)
        : "d" (port)
    );

    return val;
}
