#include <stdint.h>

uint8_t read_imr(void);
void mask_irq(uint8_t irq);
void unmask_irq(uint8_t irq);