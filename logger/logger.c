#include "logger.h"
#include "utils/print.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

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

    print_to_screen("[");
    print_to_screen(state_str);
    print_to_screen("] ");
    print_to_screen(message);
    print_to_screen("\n");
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