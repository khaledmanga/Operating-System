#include "arch/x86/idt.h"
#include "kernel/logger.h"
#include "kernel/tty.h"

void kernel_main(void) {
    tty_clear();
    INFO("Kernel start");
    idt_init();
    INFO("IDT initialized");

    int a = 10;
    int b = 0;

    int result = a / b;

    (void)result;

    for (;;) {
        __asm__ volatile ("hlt");
    }
}