#ifndef INCLUDE_DRIVERS_KEYBOARD_H
#define INCLUDE_DRIVERS_KEYBOARD_H

char read_from_keyboard(void);
void ps2_keyboard_irq_handler(void);
void print_char_from_keyboard(char c);

#endif