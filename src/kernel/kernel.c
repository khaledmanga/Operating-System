#include "arch/x86/idt.h"
#include "arch/x86/irq.h"
#include "arch/x86/imr.h"
#include "arch/x86/irr.h"
#include "arch/x86/pic.h"
#include "kernel/logger.h"
#include "kernel/tty.h"

void kernel_main(void) {
    tty_clear();
    INFO("Kernel start");
    idt_init();
    irq_init();
    pic_init();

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

    for (;;) {
        __asm__ volatile ("hlt");
    }
}