#include "exception.h"

__attribute__((noreturn))
void exception_handler(void) {
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}