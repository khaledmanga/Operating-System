#ifndef LOGGER_LOGGER_H
#define LOGGER_LOGGER_H

#include "../include/common.h"

void log_message(log_state_t state, const char *message);
void INFO(const char* message);
void DEBUG(const char* message);
void ERROR(const char* message);
void WARN(const char* message);

#endif