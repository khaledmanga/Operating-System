#include "arch/x86/idt.h"
#include "arch/x86/irq.h"
#include "arch/x86/imr.h"
#include "arch/x86/irr.h"
#include "arch/x86/pic.h"
#include "arch/x86/pit.h"
#include "kernel/logger.h"
#include "kernel/pmm.h"
#include "kernel/tty.h"

static void tty_write_uint32(uint32_t value) {
    char buffer[11];
    char *end = buffer + sizeof(buffer) - 1;
    *end = '\0';

    do {
        *(--end) = (char)('0' + (value % 10));
        value /= 10;
    } while (value != 0);

    tty_write(end);
}

void kernel_main(void) {
    tty_clear();
    INFO("Kernel start");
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

    INFO("Press one key: ");
    __asm__ volatile ("sti");

    uint32_t last_printed_tick = 0;
    for (;;) {
        __asm__ volatile ("hlt");
        uint32_t ticks = pit_get_ticks();
        if (ticks - last_printed_tick >= 1000) {
            tty_write("Tick: ");
            tty_write_uint32(ticks);
            tty_write("\n");
            last_printed_tick = ticks;
        }
    }
}