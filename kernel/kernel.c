
#define VGA_MEMORY 0xB8000
#define VGA_WIDTH  80
#define VGA_HEIGHT 25

void clear_screen(void)
{
    volatile unsigned short *vga = (volatile unsigned short *)VGA_MEMORY;

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        vga[i] = (0x0F << 8) | ' ';
    }
}

void kernel_main(void)
{
    volatile unsigned short *vga = (volatile unsigned short *)VGA_MEMORY;

    clear_screen();

    const char *message = "Hello from Kernel!";

    for (int i = 0; message[i] != '\0'; i++)
    {
        vga[i] = (0x0F << 8) | message[i];
    }

    while (1)
    {
        __asm__ volatile ("hlt");
    }
}
