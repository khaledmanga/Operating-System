#include "../interrupts/idt.h"
#include "../logger/logger.h"
#include "../utils/print.h"

void kernel_main(void) {
    clear_screen();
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