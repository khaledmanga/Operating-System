#include "../interrupts/idt.h"
#include "../logger/logger.h"

void kernel_main(void) {
    INFO("Kernel start\n");
    idt_init();
    INFO("IDT initialized\n");

    int a = 10;
    int b = 0;

    int result = a / b;

    (void)result;

    for (;;) {
        __asm__ volatile ("hlt");
    }
}