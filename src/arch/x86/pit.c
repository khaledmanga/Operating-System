#include "arch/x86/pit.h"
#include "arch/x86/io.h"

/** 
* PIT receives a clock signal from the system's clock generation circuit
*/

/**
* With PIT 8253/8254, the input clock frequency is 1.193182 MHz (1,193,182 Hz)
*/

#define PIT_FREQUENCY 1193182

static volatile uint32_t timer_ticks = 0;

void pit_init(uint32_t frequency) {
    if (frequency == 0) {
        return;
    }

    /**
    * frequency is the number of times what we want the PIT to trigger an interrupt in one second
    * Use the incoming signal as the divisor, then wrap it in a one-shot send-time interrupt
    */
    uint32_t divisor = PIT_FREQUENCY / frequency;

    // Channel 0, LSB/MSB, mode 3 (square wave generator)
    write_port(0x43, 0x36);

    // Send the frequency divisor to channel 0
    write_port(0x40, (uint8_t)(divisor & 0xFF)); // LSB
    write_port(0x40, (uint8_t)((divisor >> 8) & 0xFF)); // MSB
}

void timer_handler(void) {
    timer_ticks++;
}

uint32_t pit_get_ticks(void) {
    return timer_ticks;
}