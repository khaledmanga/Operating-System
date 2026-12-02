#include <stdint.h>
#include "arch/x86/io.h"

void pic_init(void);
void pic_send_eoi(uint8_t irq);