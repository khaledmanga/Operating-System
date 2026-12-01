#include "arch/x86/idt.h"
#include "drivers/ps2_keyboard.h"
#include "kernel/logger.h"
#include "kernel/tty.h"

void kernel_main(void) {
    tty_clear();
    INFO("Kernel start");
    idt_init();
    __asm__ volatile ("int 13");
    INFO("Press one key: ");
    char c = read_from_keyboard();
    print_char_from_keyboard(c);

    for (;;) {
        __asm__ volatile ("hlt");
    }
}