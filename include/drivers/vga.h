#ifndef INCLUDE_DRIVERS_VGA_H
#define INCLUDE_DRIVERS_VGA_H

#include <stdint.h>

void vga_update_cursor(uint8_t row, uint8_t column);
uint16_t vga_get_cursor_position(void);
void vga_put_char(char c, uint8_t row, uint8_t column);
void vga_clear(void);

#endif
