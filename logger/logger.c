#include "logger.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

static volatile uint16_t *const VGA_MEMORY = (volatile uint16_t *)0xB8000;
static uint32_t row;
static uint32_t column;

static void logger_put_char(char c) {
    if (c == '\n') {
        column = 0;
        if (row < VGA_HEIGHT - 1) {
            ++row;
        } else {
            for (uint32_t y = 1; y < VGA_HEIGHT; ++y) {
                for (uint32_t x = 0; x < VGA_WIDTH; ++x) {
                    VGA_MEMORY[(y - 1) * VGA_WIDTH + x] =
                        VGA_MEMORY[y * VGA_WIDTH + x];
                }
            }

            for (uint32_t x = 0; x < VGA_WIDTH; ++x) {
                VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
                    (uint16_t)0x0720;
            }
        }
        return;
    }

    VGA_MEMORY[row * VGA_WIDTH + column] =
        (uint16_t)((uint8_t)0x07 << 8) | (uint8_t)c;

    if (++column >= VGA_WIDTH) {
        column = 0;
        if (row < VGA_HEIGHT - 1) {
            ++row;
        }
    }
}

void log_message(log_state_t state, const char *message) {
    const char *state_str;

    switch (state) {
        case LOG_DEBUG:
            state_str = "DEBUG";
            break;
        case LOG_ERROR:
            state_str = "ERROR";
            break;
        case LOG_WARN:
            state_str = "WARN";
            break;
        case LOG_INFO:
        default:
            state_str = "INFO";
            break;
    }

    logger_put_char('[');
    while (*state_str) {
        logger_put_char(*state_str++);
    }
    logger_put_char(']');
    logger_put_char(' ');

    while (*message) {
        logger_put_char(*message++);
    }
}

void INFO(const char *message) {
    log_message(LOG_INFO, message);
}

void DEBUG(const char *message) {
    log_message(LOG_DEBUG, message);
}

void ERROR(const char *message) {
    log_message(LOG_ERROR, message);
}

void WARN(const char *message) {
    log_message(LOG_WARN, message);
}