
#include "task/task.h"

void task_init(task_t* task, uint32_t id)
{
    task->id = id;

    task->kernel_stack_top =
        (uint32_t)(task->kernel_stack + KERNEL_STACK_SIZE);
}
