#include "drivers/ps2_keyboard.h"
#include "arch/x86/io.h"
#include "kernel/tty.h"

static const char scancode_to_ascii[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4',
    [0x06] = '5', [0x07] = '6', [0x08] = '7', [0x09] = '8',
    [0x0A] = '9', [0x0B] = '0', [0x0C] = '-', [0x0D] = '=',
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r',
    [0x14] = 't', [0x15] = 'y', [0x16] = 'u', [0x17] = 'i',
    [0x18] = 'o', [0x19] = 'p',
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f',
    [0x22] = 'g', [0x23] = 'h', [0x24] = 'j', [0x25] = 'k',
    [0x26] = 'l',
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v',
    [0x30] = 'b', [0x31] = 'n', [0x32] = 'm',
    [0x39] = ' '
};

static char translate_scancode(uint8_t scancode) {
    if (scancode >= sizeof(scancode_to_ascii)) {
        return '\0';
    }

    return scancode_to_ascii[scancode];
}

char read_from_keyboard(void) {
    for (;;) {
        while (!(read_port(0x64) & 0x01)) {
        }

        uint8_t scancode = read_port(0x60);
        char character = translate_scancode(scancode);
        if (character != '\0') {
            return character;
        }
    }
}

void ps2_keyboard_irq_handler(void) {
    uint8_t scancode = read_port(0x60);
    if (scancode & 0x80) {
        return;
    }

    char character = translate_scancode(scancode);
    if (character != '\0') {
        print_char_from_keyboard(character);
    }
}

void print_char_from_keyboard(char c) {
    char message[2] = { c, '\0' };
    tty_write(message);
}
