#include "arch/x86/exception.h"
#include "kernel/tty.h"

static void tty_write_hex32(uint32_t value)
{
    static const char digits[] = "0123456789ABCDEF";
    char buffer[9];

    for (uint32_t i = 0; i < 8; i++) {
        uint32_t shift = (7u - i) * 4u;
        buffer[i] = digits[(value >> shift) & 0xFu];
    }
    buffer[8] = '\0';
    tty_write(buffer);
}

static void page_fault_handler(uint32_t error_code)
{
    uint32_t fault_address;
    __asm__ volatile("mov %0, cr2" : "=r"(fault_address));

    ERROR("Page fault");
    tty_write("  Address: 0x");
    tty_write_hex32(fault_address);
    tty_write("\n  Type: ");
    tty_write((error_code & 1u) ? "protection violation" : "not present");
    tty_write((error_code & 2u) ? ", write" : ", read");
    tty_write((error_code & 4u) ? ", user mode" : ", supervisor mode");
    if (error_code & 8u) {
        tty_write(", reserved-bit violation");
    }
    if (error_code & 16u) {
        tty_write(", instruction fetch");
    }
    tty_write("\n");
}

__attribute__((noreturn))
void exception_handler(uint32_t vector, uint32_t error_code)
{
    ERROR("Exception occurred");

    if (vector == 14u) {
        page_fault_handler(error_code);
    }

    tty_write("Exception: ");
    if (vector < 32u) {
        tty_write(exception_names[vector]);
    } else {
        tty_write("Unknown");
    }
    tty_write("\n");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}