#include "arch/x86/irq.h"
#include "arch/x86/idt.h"
#include "arch/x86/pic.h"
#include "arch/x86/pit.h"
#include "drivers/ps2_keyboard.h"

void irq_init(void)
{
    for (uint8_t i = 0; i < 16; i++)
    {
        idt_set_descriptor(32 + i, irq_stub_table[i], 0x8E);
    }
}

void irq_handler(uint32_t irq)
{
    if(irq == 0) {
        timer_handler();
    } else if (irq == 1) {
        ps2_keyboard_irq_handler();
    }

    pic_send_eoi(irq);
}