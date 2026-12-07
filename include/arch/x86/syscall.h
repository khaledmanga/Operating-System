#ifndef INCLUDE_ARCH_X86_SYSCALL_H
#define INCLUDE_ARCH_X86_SYSCALL_H

#include <stdint.h>

#define USER_SYSCALL_PING   1u
#define USER_SYSCALL_REPORT 2u

uint32_t syscall_handler(uint32_t number);

#endif
