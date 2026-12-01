#ifndef TIMER_H
#define TIMER_H
#include <stdint.h>

#define PIT_BASE_FREQ 1193182 // (the motherboard crystal frequency in Hz).
#define PIT_CHANNEL0 0x40 //(Channel 0 Data Port).
#define PIT_COMMAND  0x43 //(Mode/Command Register Port).
			  //
void timer_init(uint32_t frequency);

#endif
