#include "arch/x86/exception.h"
#include "kernel/tty.h"

__attribute__((noreturn))
void exception_handler(uint32_t vector, uint32_t error_code) {
    INFO("Exception occurred!\n");
    tty_write("Exception: ");
    tty_write(exception_names[vector]);
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}