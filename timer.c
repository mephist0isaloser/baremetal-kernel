#include "timer.h"
#include "isr.h"
#include "io.h"

extern void vga_print_hex(uint32_t val, uint8_t color, int start_x, int start_y);

static volatile uint32_t tick = 0;

static void timer_callback(struct registers *regs) {
	(void)regs;
	tick++;
	vga_print_hex(tick, 0x1F, 0, 2);
}

void timer_init(uint32_t frequency) {
	if (frequency == 0) {
		return;
	}

	irq_install_handler(0, timer_callback);

	uint32_t divisor = PIT_BASE_FREQ / frequency;

	outb(PIT_COMMAND, 0x36);
	outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));
	outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF));
}
