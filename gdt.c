#include "gdt.h"

#define GDT_ENTRIES 3

static struct gdt_entry gdt[GDT_ENTRIES];
static struct gdt_ptr gp;

extern void gdt_flush(uint32_t gdt_ptr_addr);

static void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
	gdt[num].base_low = ((1<<16)-1) & base;
	gdt[num].base_middle = (base >> 16) & 0xFF;;
	gdt[num].base_high = (base>>24)& 0xFF;	
	gdt[num].limit_low = ((1<<16)-1) & limit;
	gdt[num].granularity = ((gran>>4)<<4)|((limit>>16)& 0x0F);
	gdt[num].access = access;	
}

void gdt_init(void){
	gp.limit = sizeof(struct gdt_entry)*GDT_ENTRIES -1;
	gp.base = (uint32_t)&gdt;
	gdt_set_gate(0,0,0,0,0);
	gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0xCF);
	gdt_set_gate(2, 0, 0xFFFFF, 0X92, 0xCF);
	gdt_flush((uint32_t)&gp);
}
