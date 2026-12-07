#include "arch/x86/idt.h"
#include "arch/x86/gdt.h"
#include "arch/x86/tss.h"
#include "arch/x86/exception.h"
#include "arch/x86/irq.h"
#include "arch/x86/imr.h"
#include "arch/x86/irr.h"
#include "arch/x86/pic.h"
#include "arch/x86/pit.h"
#include "arch/x86/pmm.h"
#include "arch/x86/virtual_memory.h"
#include "kernel/logger.h"
#include "kernel/tty.h"
#include "libk/string.h"
#include "process/user_memory.h"
#include "task/task.h"

extern uint8_t user_program_start[];
extern uint8_t user_program_end[];
extern void enter_user_mode(uint32_t user_eip, uint32_t user_esp)
    __attribute__((noreturn));

static uint8_t user_kernel_stack[KERNEL_STACK_SIZE]
    __attribute__((aligned(16)));

static bool paging_test_user_pages(void)
{
    user_memory_t memory;
    if (user_memory_create(&memory) != 0) {
        return false;
    }

    uint32_t code_pd_index = (memory.code_virtual >> 22) & 0x3FF;
    uint32_t code_pt_index = (memory.code_virtual >> 12) & 0x3FF;
    uint32_t stack_pd_index = (memory.stack_virtual >> 22) & 0x3FF;
    uint32_t stack_pt_index = (memory.stack_virtual >> 12) & 0x3FF;
    page_table_t *code_table = (page_table_t*)(
        page_directory.entries[code_pd_index] & PAGE_FRAME_MASK
    );
    page_table_t *stack_table = (page_table_t*)(
        page_directory.entries[stack_pd_index] & PAGE_FRAME_MASK
    );
    uint32_t program_size = (uint32_t)(
        (uintptr_t)user_program_end - (uintptr_t)user_program_start
    );

    bool user_mappings_valid =
        (page_directory.entries[code_pd_index] & PAGE_USER) &&
        (code_table->entries[code_pt_index] & PAGE_USER) &&
        !(code_table->entries[code_pt_index] & PAGE_WRITABLE) &&
        (page_directory.entries[stack_pd_index] & PAGE_USER) &&
        (stack_table->entries[stack_pt_index] & PAGE_USER) &&
        (stack_table->entries[stack_pt_index] & PAGE_WRITABLE) &&
        memcmp(
            (void*)memory.code_physical,
            user_program_start,
            program_size
        ) == 0 &&
        ((uint8_t*)memory.stack_physical)[0] == 0;

    for (uint32_t i = 0; i < PAGE_TABLES_INITIAL_COUNT; i++) {
        if (page_directory.entries[i] & PAGE_USER) {
            user_mappings_valid = false;
        }
        for (uint32_t j = 0; j < PAGE_ENTRIES; j++) {
            if (page_tables[i].entries[j] & PAGE_USER) {
                user_mappings_valid = false;
            }
        }
    }

    uint32_t code_physical;
    uint32_t stack_physical;
    bool code_unmapped =
        paging_unmap_page(memory.code_virtual, &code_physical);
    bool stack_unmapped =
        paging_unmap_page(memory.stack_virtual, &stack_physical);
    if (code_unmapped) {
        user_mappings_valid &= code_physical == memory.code_physical;
        pmm_free_page(code_physical);
    }
    if (stack_unmapped) {
        user_mappings_valid &= stack_physical == memory.stack_physical;
        pmm_free_page(stack_physical);
    }
    return user_mappings_valid && code_unmapped && stack_unmapped;
}

void kernel_main(void) {
    tty_clear();
    INFO("Kernel start");
    uint32_t stack_top =
        (uint32_t)(user_kernel_stack + KERNEL_STACK_SIZE);

    tss_init(stack_top);
    INFO("Initializing Global Descriptor Table");
    gdt_init();
    INFO("Initializing Physical Memory Manager");
    pmm_init();
    uint32_t test_page = pmm_allocate_page();
    if (test_page == (uint32_t)-1) {
        ERROR("PMM allocation failed");
    } else {
        if (pmm_is_page_free(test_page / 4096u)) {
            ERROR("PMM allocation state is incorrect");
        } else {
            INFO("PMM allocation succeeded");
        }
        pmm_free_page(test_page);
        if (!pmm_is_page_free(test_page / 4096u)) {
            ERROR("PMM free failed");
        } else {
            INFO("PMM free succeeded");
        }
    }
    INFO("Initializing Interrupt Descriptor Table");
    idt_init();
    INFO("Initializing Paging");
    paging_init();
    INFO("Testing Virtual Memory");
    uint32_t vm_address = vm_allocate_pages(2, PAGE_WRITABLE);
    if (vm_address == (uint32_t)-1) {
        ERROR("Virtual memory allocation failed");
    } else {
        volatile uint32_t *vm_words = (volatile uint32_t *)vm_address;
        vm_words[0] = 0x12345678u;
        vm_words[PAGE_SIZE / sizeof(uint32_t)] = 0x87654321u;

        if (vm_words[0] != 0x12345678u ||
            vm_words[PAGE_SIZE / sizeof(uint32_t)] != 0x87654321u ||
            paging_get_physical_address(vm_address) == 0) {
            ERROR("Virtual memory mapping test failed");
        } else {
            INFO("Virtual memory mapping test passed");
        }

        if (!paging_protect_page(vm_address, 0)) {
            ERROR("Read-only page protection failed");
        } else if (!paging_protect_page(vm_address, PAGE_WRITABLE)) {
            ERROR("Writable page protection restore failed");
        }

        if (!vm_free_pages(vm_address, 2)) {
            ERROR("Virtual memory release failed");
        } else if (paging_get_physical_address(vm_address) != 0) {
            ERROR("Virtual memory unmap test failed");
        } else {
            INFO("Virtual memory allocation and release passed");
        }
    }
    if (!paging_test_user_pages()) {
        ERROR("User page mapping test failed");
    } else {
        INFO("User code, stack, and kernel page permissions passed");
    }
    user_memory_t active_user_memory;
    if (user_memory_create(&active_user_memory) != 0) {
        ERROR("Failed to create the user program memory");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }
    INFO("Initializing Programmable Request Controller");
    irq_init();
    INFO("Initializing Programmable Interrupt Controller");
    pic_init();
    INFO("Initializing Programmable Interval Timer");
    pit_init(1000);
    unmask_irq(0);

    uint8_t master_irr = read_master_irr();
    uint8_t slave_irr = read_slave_irr();
    if (master_irr == 0 && slave_irr == 0) {
        INFO("PIC IRR registers are clear");
    } else {
        INFO("PIC IRR registers report pending IRQs");
    }

    mask_irq(1);
    if (!(read_imr() & (1u << 1))) {
        ERROR("Failed to verify masking PIC IRQ1");
    } else {
        unmask_irq(1);
        if (read_imr() & (1u << 1)) {
            ERROR("Failed to unmask PIC IRQ1");
        } else {
            INFO("PIC IRQ1 unmasked");
        }
    }

    exception_reset_user_boundary_faults();
    INFO("Switching to Ring 3 user program");
    enter_user_mode(
        active_user_memory.code_virtual,
        active_user_memory.stack_virtual + PAGE_SIZE - 16u
    );
}