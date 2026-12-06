#ifndef LIBK_STDIO_H
#define LIBK_STDIO_H

#include <stddef.h>

size_t itoa(int value, char* buffer, int base);
size_t utoa(unsigned int value, char* buffer, int base);

#endif
