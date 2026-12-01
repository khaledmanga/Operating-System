void kernel_main(void) {
    idt_init();

    int a = 10;
    int b = 0;

    int result = a / b;

    (void)result;

    for (;;) {
        __asm__ volatile ("hlt");
    }
}