
#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#define KERNEL_STACK_SIZE 4096

typedef struct task
{
    uint32_t id;

    uint8_t kernel_stack[KERNEL_STACK_SIZE];

    uint32_t kernel_stack_top;

} task_t;

#endif
