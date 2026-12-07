#include "process/user_memory.h"
#include "arch/x86/pmm.h"
#include "arch/x86/virtual_memory.h"
#include "libk/string.h"

extern uint8_t user_program_start[];
extern uint8_t user_program_end[];

int user_memory_create(user_memory_t *memory)
{
    if (memory == 0) {
        return -1;
    }

    uintptr_t program_start = (uintptr_t)user_program_start;
    uintptr_t program_end = (uintptr_t)user_program_end;
    if (program_end <= program_start ||
        program_end - program_start > PAGE_SIZE) {
        return -1;
    }

    uint32_t code_frame = pmm_allocate_page();
    if (code_frame == (uint32_t)-1) {
        return -1;
    }

    uint32_t stack_frame = pmm_allocate_page();
    if (stack_frame == (uint32_t)-1) {
        pmm_free_page(code_frame);
        return -1;
    }

    if (code_frame >= PAGE_IDENTITY_MAP_LIMIT ||
        stack_frame >= PAGE_IDENTITY_MAP_LIMIT) {
        pmm_free_page(code_frame);
        pmm_free_page(stack_frame);
        return -1;
    }

    memset((void*)code_frame, 0, PAGE_SIZE);
    memset((void*)stack_frame, 0, PAGE_SIZE);
    memcpy(
        (void*)code_frame,
        user_program_start,
        program_end - program_start
    );

    if (!paging_map_page(
            USER_CODE_VADDR,
            code_frame,
            PAGE_PRESENT | PAGE_USER)) {
        pmm_free_page(code_frame);
        pmm_free_page(stack_frame);
        return -1;
    }

    if (!paging_map_page(
            USER_STACK_VADDR,
            stack_frame,
            PAGE_PRESENT | PAGE_WRITABLE | PAGE_USER)) {
        if (paging_unmap_page(USER_CODE_VADDR, 0)) {
            pmm_free_page(code_frame);
        }
        pmm_free_page(stack_frame);
        return -1;
    }

    memory->code_physical = code_frame;
    memory->stack_physical = stack_frame;
    memory->code_virtual = USER_CODE_VADDR;
    memory->stack_virtual = USER_STACK_VADDR;
    return 0;
}
