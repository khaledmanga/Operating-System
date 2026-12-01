#include "kernel/logger.h"
#include "kernel/tty.h"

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

    tty_write("[");
    tty_write(state_str);
    tty_write("] ");
    tty_write(message);
    tty_write("\n");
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