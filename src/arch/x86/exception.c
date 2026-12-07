#include <stdbool.h>
#include "arch/x86/exception.h"
#include "process/user_memory.h"
#include "kernel/tty.h"

static volatile uint32_t user_boundary_faults;

extern uint8_t user_program_start[];
extern uint8_t user_program_code_write_fault[];
extern uint8_t user_program_after_code_write[];
extern uint8_t user_program_kernel_read_fault[];
extern uint8_t user_program_after_kernel_read[];

void exception_reset_user_boundary_faults(void)
{
    user_boundary_faults = 0;
}

uint32_t exception_user_boundary_faults(void)
{
    return user_boundary_faults;
}

static void tty_write_hex32(uint32_t value)
{
    static const char digits[] = "0123456789ABCDEF";
    char buffer[9];

    for (uint32_t i = 0; i < 8; i++) {
        uint32_t shift = (7u - i) * 4u;
        buffer[i] = digits[(value >> shift) & 0xFu];
    }
    buffer[8] = '\0';
    tty_write(buffer);
}

static uint32_t user_program_address(const uint8_t *symbol)
{
    return USER_CODE_VADDR +
        (uint32_t)((uintptr_t)symbol - (uintptr_t)user_program_start);
}

static bool recover_user_boundary_fault(
    uint32_t error_code,
    uint32_t *saved_eip
)
{
    uint32_t fault_address;
    __asm__ volatile("mov %0, cr2" : "=r"(fault_address));

    if ((error_code & 0x5u) != 0x5u) {
        return false;
    }

    if (fault_address == USER_CODE_VADDR &&
        (error_code & 0x2u) &&
        *saved_eip == user_program_address(user_program_code_write_fault)) {
        user_boundary_faults |= USER_BOUNDARY_CODE_WRITE;
        *saved_eip = user_program_address(user_program_after_code_write);
        return true;
    }

    if (fault_address == 0x00010000u &&
        !(error_code & 0x2u) &&
        *saved_eip == user_program_address(user_program_kernel_read_fault)) {
        user_boundary_faults |= USER_BOUNDARY_KERNEL_READ;
        *saved_eip = user_program_address(user_program_after_kernel_read);
        return true;
    }

    return false;
}

static void page_fault_handler(uint32_t error_code)
{
    uint32_t fault_address;
    __asm__ volatile("mov %0, cr2" : "=r"(fault_address));

    ERROR("Page fault");
    tty_write("  Address: 0x");
    tty_write_hex32(fault_address);
    tty_write("\n  Type: ");
    tty_write((error_code & 1u) ? "protection violation" : "not present");
    tty_write((error_code & 2u) ? ", write" : ", read");
    tty_write((error_code & 4u) ? ", user mode" : ", supervisor mode");
    if (error_code & 8u) {
        tty_write(", reserved-bit violation");
    }
    if (error_code & 16u) {
        tty_write(", instruction fetch");
    }
    tty_write("\n");
}

__attribute__((noreturn))
static void fatal_exception(uint32_t vector, uint32_t error_code)
{
    ERROR("Exception occurred");

    if (vector == 14u) {
        page_fault_handler(error_code);
    }

    tty_write("Exception: ");
    if (vector < 32u) {
        tty_write(exception_names[vector]);
    } else {
        tty_write("Unknown");
    }
    tty_write("\n");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

void exception_handler(
    uint32_t vector,
    uint32_t error_code,
    uint32_t *saved_eip
)
{
    if (vector == 14u &&
        recover_user_boundary_fault(error_code, saved_eip)) {
        return;
    }

    fatal_exception(vector, error_code);
}
