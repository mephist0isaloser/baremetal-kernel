// for uint8_t and other similar types
# include <stdint.h>
# include "io.h"
# include "gdt.h"
# include "idt.h"
# include "isr.h"
// display ports etc

# define VGA_ADDRESS ((volatile uint16_t*)0xB8000)
# define VGA_COLS 80
# define VGA_ROWS 25
// Seed can be any non-zero number
static uint32_t prng_state = 0x12345678;

// colors for the display
# define COLOR_BLACK 0x0
# define COLOR_BLUE 0x1
# define COLOR_GREEN 0x2
# define COLOR_RED 0x4
# define COLOR_WHITE 0xF

// functions 
static inline uint8_t vga_color(uint8_t bg, uint8_t fg){
	return (bg<<4) |(fg & 0x0F);
}
void vga_putchar(char c, uint8_t color,int x, int y) {
	if (x >= VGA_COLS || y >= VGA_ROWS || x < 0 || y < 0) {
		return;
	}
	volatile uint16_t* vga_output = VGA_ADDRESS;
	vga_output[(y*VGA_COLS)+x] = ((uint16_t)color << 8) | (uint8_t)c;
}
void vga_clear(uint8_t color){
	uint16_t blank = ((uint16_t)color << 8) | ' ';
	for ( int i = 0; i < VGA_ROWS*VGA_COLS ; i++){
	VGA_ADDRESS[i] = blank;
	}
}
void vga_print_sentence(const char* str,uint8_t color, int start_x, int start_y){
	int x = start_x;
	int y = start_y;
	if ( start_x > VGA_COLS || start_y > VGA_ROWS) {
		return;
	}
	for(int i = 0; str[i] != '\0'; i++) {
		if(x>=VGA_COLS) {
		y++;
		x = start_x;
		}
	vga_putchar(str[i], color, x, y);
	x++;
	if(y>VGA_ROWS){
	return;
	}
	}
}

// Returns a pseudo-random 32-bit unsigned integer
uint32_t rand32(void) {
    uint32_t x = prng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    prng_state = x;
    return x;
}
void fill_random_matrix(void) {
    for (int i = 0; i < VGA_ROWS * VGA_COLS; i++) {
		uint32_t r = rand32();

	        uint8_t fg = r & 0x0F;          // Bits 0-3
		uint8_t bg = (r >> 4) & 0x07;   // Bits 4-6
		uint8_t color = (bg << 4) | fg;
		// Printable ASCII from 32 (' ') to 126 ('~')
		char c = (char)(32 + ((r >> 8) % 95));

		VGA_ADDRESS[i] = ((uint16_t)color << 8) | (uint8_t)c;
	}
}
void delay(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile("nop");
    }
}
void update_cursor(int x, int y) {
uint16_t pos = (y*VGA_COLS)+x;
outb(0x3D4, 0x0E);
outb(0x3D5, (pos>>8));
outb(0x3D4, 0x0F);
outb(0x3D5, (pos & 0xFF));

}
void vga_print_hex(uint32_t val, uint8_t color, int start_x, int start_y){
	char str[] = "0x12345678";
	for(int i = 2; i < 10; i++){
		uint8_t	digit = (val >> (36-i*4))&0xF;
		str[i] = (digit < 10)?('0'+digit):('A'+digit - 10); 
	}	
	vga_print_sentence(str, color, start_x, start_y);	
}

void kmain(void) {
    __asm__ volatile ("cli");   // Turn off hardware interrupts
    gdt_init();
    idt_init();
	isr_install();
    uint8_t theme = vga_color(COLOR_BLUE, COLOR_WHITE);
    vga_clear(theme);
   vga_print_sentence("IDT AND GDT ONLINE!", theme, 0, 0);
    update_cursor(20, 0);
//	__asm__ volatile ("ud2");
	// TEST 1: Divide by Zero (Vector 0)
//     __asm__ volatile ("int $0");

    // TEST 2: Breakpoint (Vector 3)
//     __asm__ volatile ("int $3");

    // TEST 3: Invalid Opcode (Vector 6)
    // __asm__ volatile ("ud2");

    // TEST 4: General Protection Fault (Vector 13)
// __asm__ volatile ("mov %0, %%ds" : : "r" (0xFFFF));
	// Deliberate CPU trap: Divide by Zero (Exception 0)
    volatile int numerator = 10;
    volatile int denominator = 0;
    volatile int result = numerator / denominator;
    (void)result;
//	vga_print_hex(0x1BADB002, theme, 3, 5);
    while (1) {
        __asm__ volatile("hlt");
    }
}
