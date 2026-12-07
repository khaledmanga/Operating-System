#include <stdbool.h>
#include "arch/x86/exception.h"
#include "arch/x86/syscall.h"
#include "kernel/logger.h"

static bool user_syscall_ping_seen;
static bool user_result_reported;

uint32_t syscall_handler(uint32_t number)
{
    if (number == USER_SYSCALL_PING) {
        user_syscall_ping_seen = true;
        return 0;
    }

    if (number == USER_SYSCALL_REPORT) {
        if (user_result_reported) {
            return 0;
        }
        user_result_reported = true;

        if (user_syscall_ping_seen &&
            exception_user_boundary_faults() ==
                (USER_BOUNDARY_CODE_WRITE | USER_BOUNDARY_KERNEL_READ)) {
            INFO("User/kernel transitions and protection boundary passed");
            return 0;
        }

        ERROR("User protection boundary test failed");
        return 1;
    }

    return (uint32_t)-1;
}
