#include "drivers/vga.h"
#include "arch/x86/io.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void vga_update_cursor(uint8_t row, uint8_t column) {
    uint16_t position = (uint16_t)(row * VGA_WIDTH + column);

    write_port(0x3D4, 0x0F);
    write_port(0x3D5, (uint8_t)(position & 0xFF));
    write_port(0x3D4, 0x0E);
    write_port(0x3D5, (uint8_t)((position >> 8) & 0xFF));
}

uint16_t vga_get_cursor_position(void) {
    write_port(0x3D4, 0x0F);
    uint8_t low_byte = read_port(0x3D5);
    write_port(0x3D4, 0x0E);
    uint8_t high_byte = read_port(0x3D5);

    return (uint16_t)((high_byte << 8) | low_byte);
}

void vga_put_char(char c, uint8_t row, uint8_t column) {
    volatile uint16_t *vga_memory = (volatile uint16_t *)0xB8000;
    vga_memory[row * VGA_WIDTH + column] = (0x07 << 8) | (uint8_t)c;
    vga_update_cursor(row, column);
}

void vga_clear(void) {
    volatile uint16_t *vga_memory = (volatile uint16_t *)0xB8000;

    for (uint8_t row = 0; row < VGA_HEIGHT; ++row) {
        for (uint8_t column = 0; column < VGA_WIDTH; ++column) {
            vga_memory[row * VGA_WIDTH + column] = (0x07 << 8) | ' ';
        }
    }

    vga_update_cursor(0, 0);
}
