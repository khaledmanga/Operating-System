#include "arch/x86/pic.h"

void pic_init(void) {
    // IWC1: Initialize the PIC (Programmable Interrupt Controller)
    write_port(0x20, 0x11); 
    write_port(0xA0, 0x11); 

    // IWC2: Set the vector offset for the master and slave PICs
    write_port(0x21, 0x20);
    write_port(0xA1, 0x28);

    // IWC3: Tell the master PIC that there is a slave PIC at IRQ2 (0000 0100)
    write_port(0x21, 0x04);
    write_port(0xA1, 0x02);

    // IWC4: Set the PICs to operate in 8086/88 (MCS-80/85) mode
    write_port(0x21, 0x01);
    write_port(0xA1, 0x01);
}

void pic_send_eoi(uint8_t irq)
{
    if (irq >= 8)
    {
        write_port(0xA0, 0x20);
    }

    write_port(0x20, 0x20);
}