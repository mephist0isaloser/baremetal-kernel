#include <stdint.h>
#include "io.h"
#include "gdt.h"
#include "idt.h"
#include "isr.h"
#include "pic.h"
#include "timer.h"
/* ==========================================================================
 * Hardware Constants & Memory Mappings
 * ========================================================================== */
#define VGA_ADDRESS		((volatile uint16_t *)0xB8000)
#define VGA_COLS		80
#define VGA_ROWS		25
#define VGA_TOTAL_CELLS	(VGA_COLS * VGA_ROWS)

/* VGA 4-Bit Color Palette */
#define COLOR_BLACK			0x0
#define COLOR_BLUE			0x1
#define COLOR_GREEN			0x2
#define COLOR_CYAN			0x3
#define COLOR_RED			0x4
#define COLOR_MAGENTA		0x5
#define COLOR_BROWN			0x6
#define COLOR_LIGHT_GREY	0x7
#define COLOR_DARK_GREY		0x8
#define COLOR_LIGHT_BLUE	0x9
#define COLOR_LIGHT_GREEN	0xA
#define COLOR_LIGHT_CYAN	0xB
#define COLOR_LIGHT_RED		0xC
#define COLOR_LIGHT_MAGENTA	0xD
#define COLOR_LIGHT_BROWN	0xE
#define COLOR_WHITE			0xF

/* ==========================================================================
 * VGA Driver Functions
 * ========================================================================== */

/**
 * Combines 4-bit background and 4-bit foreground colors into a single
 * 8-bit attribute byte.
 */
static inline uint8_t vga_color(uint8_t bg, uint8_t fg) {
	return (bg << 4) | (fg & 0x0F);
}

/**
 * Writes a single ASCII character and color attribute to coordinates (x, y).
 */
void vga_putchar(char c, uint8_t color, int x, int y) {
	if (x < 0 || x >= VGA_COLS || y < 0 || y >= VGA_ROWS) {
		return;
	}
	VGA_ADDRESS[(y * VGA_COLS) + x] = ((uint16_t)color << 8) | (uint8_t)c;
}

/**
 * Clears the screen by flooding every cell with an ASCII space.
 */
void vga_clear(uint8_t color) {
	uint16_t blank = ((uint16_t)color << 8) | ' ';
	for (int i = 0; i < VGA_TOTAL_CELLS; i++) {
		VGA_ADDRESS[i] = blank;
	}
}

/**
 * Updates the hardware blinking text cursor position via the CRT controller.
 */
void update_cursor(int x, int y) {
	uint16_t pos = (y * VGA_COLS) + x;

	// Send high byte to register 14 (0x0E)
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t)(pos >> 8));

	// Send low byte to register 15 (0x0F)
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t)(pos & 0xFF));
}

/**
 * Prints a null-terminated string starting at (start_x, start_y) with line wrapping.
 */
void vga_print_sentence(const char *str, uint8_t color, int start_x, int start_y) {
	if (start_x < 0 || start_x >= VGA_COLS || start_y < 0 || start_y >= VGA_ROWS) {
		return;
	}

	int x = start_x;
	int y = start_y;

	for (int i = 0; str[i] != '\0'; i++) {
		if (x >= VGA_COLS) {
			x = start_x;
			y++;
		}
		if (y >= VGA_ROWS) {
			return;
		}

		vga_putchar(str[i], color, x, y);
		x++;
	}
}

/**
 * Prints a 32-bit unsigned integer in hexadecimal format (e.g., 0x12345678).
 */
void vga_print_hex(uint32_t val, uint8_t color, int start_x, int start_y) {
	char str[] = "0x00000000";

	for (int i = 2; i < 10; i++) {
		uint8_t digit = (val >> (36 - (i * 4))) & 0x0F;
		str[i] = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
	}

	vga_print_sentence(str, color, start_x, start_y);
}

/* ==========================================================================
 * Diagnostics & Screen Effects
 * ========================================================================== */

static uint32_t prng_state = 0x12345678;

/**
 * 32-bit XORShift Pseudo-Random Number Generator.
 */
uint32_t rand32(void) {
	uint32_t x = prng_state;
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	prng_state = x;
	return x;
}

/**
 * Floods the entire VGA buffer with random characters and colors.
 */
void fill_random_matrix(void) {
	for (int i = 0; i < VGA_TOTAL_CELLS; i++) {
		uint32_t r = rand32();
		uint8_t fg = r & 0x0F;
		uint8_t bg = (r >> 4) & 0x07;
		uint8_t color = (bg << 4) | fg;
		char c = (char)(32 + ((r >> 8) % 95));

		VGA_ADDRESS[i] = ((uint16_t)color << 8) | (uint8_t)c;
	}
}

/**
 * Simple busy-wait loop using NOP assembly instructions.
 */
void delay(volatile uint32_t count) {
	while (count--) {
		__asm__ volatile("nop");
	}
}

/* ==========================================================================
 * Kernel Entry Point
 * ========================================================================== */
void kmain(void) {
	/* 1. Disable hardware interrupts during setup */
	__asm__ volatile("cli");

	/* 2. Core segmentation, interrupts, PIC remapping, and PIT timer */
	gdt_init();
	idt_init();
	isr_install();
	pic_remap();
	irq_install();
	timer_init(100);

	/* 3. Setup screen interface */
	uint8_t theme = vga_color(COLOR_BLUE, COLOR_WHITE);
	vga_clear(theme);
	vga_print_sentence("IDT AND GDT ONLINE!", theme, 0, 0);
	update_cursor(20, 0);

	/* 4. Unmask IRQ0 (PIT Timer) and enable hardware interrupts */
	outb(PIC1_DATA, inb(PIC1_DATA) & ~0x01);
	__asm__ volatile("sti");

	/* 5. Halt loop waiting for incoming events */
	while (1) {
		__asm__ volatile("hlt");
	}
}
