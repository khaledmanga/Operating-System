#ifndef INCLUDE_COMMON_H
#define INCLUDE_COMMON_H

#include <stdint.h>

typedef enum {
    LOG_INFO = 0,
    LOG_DEBUG,
    LOG_ERROR,
    LOG_WARN
} log_state_t;

#endif