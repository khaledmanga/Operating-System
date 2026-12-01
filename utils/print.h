#ifndef UTILS_PRINT_H
#define UTILS_PRINT_H

#include "../include/common.h"

static uint16_t vga_width = 80;
static uint8_t vga_height = 25;

static inline void write_port(uint16_t port, uint8_t val) {
    __asm__ volatile(
        "MOV DX, %1\n\t"
        "MOV AL, %0\n\t"
        "OUT DX, AL"
        :
        : "a" (val), "d" (port)
    );
}

static inline uint8_t read_port(uint16_t port) {
    uint8_t val;

    __asm__ volatile(
        "MOV DX, %1\n\t"
        "IN AL, DX"
        : "=a" (val)
        : "d" (port)
    );

    return val;
}

static void update_cursor(uint8_t row, uint8_t column) {
    uint16_t position = row * vga_width + column;

    write_port(0x3D4, 0x0F);
    write_port(0x3D5, (uint8_t)(position & 0xFF));

    write_port(0x3D4, 0x0E);
    write_port(0x3D5, (uint8_t)((position >> 8) & 0xFF));
}

static uint16_t get_cursor_position() {
    write_port(0x3D4, 0x0F);
    uint8_t low_byte = read_port(0x3D5);

    write_port(0x3D4, 0x0E);
    uint8_t high_byte = read_port(0x3D5);

    return (high_byte << 8) | low_byte;
}

static void print_char_to_screen(char c, uint8_t row, uint8_t column) {
    volatile uint16_t *vga_memory = (volatile uint16_t*)0xB8000;

    vga_memory[row * vga_width + column] = (0x07 << 8) | c;

    update_cursor(row, column);
}

static void print_to_screen(const char *message) {
   uint16_t cursor_position = get_cursor_position();
   uint8_t row = cursor_position / vga_width;
   uint8_t column = cursor_position % vga_width;

    for(int i = 0; message[i] != '\0'; ++i) {
        char c = message[i];

       if (c == '\n') {
           column = 0;
           if (row < vga_height - 1) {
               ++row;
           }
           continue;
       }

        print_char_to_screen(c, row, column);

        if (++column >= vga_width) {
            column = 0;
            if (row < vga_height - 1) {
                ++row;
            }
        }
    }

    update_cursor(row, column);
}

static void clear_screen() {
    volatile uint16_t *vga_memory = (volatile uint16_t*)0xB8000;

    for (uint8_t row = 0; row < vga_height; ++row) {
        for (uint8_t column = 0; column < vga_width; ++column) {
            vga_memory[row * vga_width + column] = (0x07 << 8) | ' ';
        }
    }

    update_cursor(0, 0);
}

#endif