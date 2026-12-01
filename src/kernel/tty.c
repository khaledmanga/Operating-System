#include "kernel/tty.h"
#include "drivers/vga.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void tty_clear(void) {
    vga_clear();
}

void tty_write(const char *message) {
    uint16_t cursor_position = vga_get_cursor_position();
    uint8_t row = (uint8_t)(cursor_position / VGA_WIDTH);
    uint8_t column = (uint8_t)(cursor_position % VGA_WIDTH);

    for (int i = 0; message[i] != '\0'; ++i) {
        char c = message[i];

        if (c == '\n') {
            column = 0;
            if (row < VGA_HEIGHT - 1) {
                ++row;
            }
            continue;
        }

        vga_put_char(c, row, column);

        if (++column >= VGA_WIDTH) {
            column = 0;
            if (row < VGA_HEIGHT - 1) {
                ++row;
            }
        }
    }

    vga_update_cursor(row, column);
}
