#include "libk/stdio.h"

static const char digits[] = "0123456789ABCDEF";

size_t utoa(unsigned int value, char* buffer, int base)
{
    if (base < 2 || base > 16)
    {
        buffer[0] = '\0';
        return 0;
    }

    char temp[32];
    size_t i = 0;

    do
    {
        temp[i++] = digits[value % base];
        value /= base;
    }
    while (value != 0);

    size_t len = i;

    for (size_t j = 0; j < len; j++)
        buffer[j] = temp[len - j - 1];

    buffer[len] = '\0';

    return len;
}

size_t itoa(int value, char* buffer, int base)
{
    if (base < 2 || base > 16)
    {
        buffer[0] = '\0';
        return 0;
    }

    if (value >= 0)
        return utoa((unsigned int)value, buffer, base);

    if (base != 10)
        return utoa((unsigned int)value, buffer, base);

    buffer[0] = '-';

    unsigned int magnitude = 0u - (unsigned int)value;

    size_t len = utoa(magnitude, buffer + 1, base);

    return len + 1;
}
