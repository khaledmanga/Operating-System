#include "arch/x86/exception.h"

__attribute__((noreturn))
void exception_handler(void) {
    INFO("Exception occurred!\n");
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}