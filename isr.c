#include "isr.h"
#include "idt.h"

extern void vga_print_sentence(const char *str, uint8_t color, int x, int y);
extern void vga_print_hex(uint32_t val, uint8_t color, int x, int y);

static void *isr_stub_table[32] = {
    isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
    isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
};

static const char *exception_messages[32] = {
    "Division By Zero", "Debug", "Non Maskable Interrupt", "Breakpoint",
    "Into Detected Overflow", "Out of Bounds", "Invalid Opcode", "No Coprocessor",
    "Double Fault", "Coprocessor Segment Overrun", "Bad TSS", "Segment Not Present",
    "Stack Fault", "General Protection Fault", "Page Fault", "Unknown Interrupt",
    "x87 FPU Floating-Point Error", "Alignment Check", "Machine Check", "SIMD Floating-Point Exception",
    "Virtualization Exception", "Control Protection Exception", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved", "Reserved", 
    "Hypervisor Injection Exception", "VMM Communication Exception", "Security Exception", "Reserved"
};

void isr_install(void) {
    for (int i = 0; i < 32; i++) {
        idt_set_gate(i, (uint32_t)isr_stub_table[i], 0x08, 0x8E);
    }
}

void fault_handler(struct registers *regs) {
    uint8_t alert_color = 0x4F; 

    if (regs->int_no < 32) {
        vga_print_sentence("KERNEL PANIC: ", alert_color, 2, 2);
        vga_print_sentence(exception_messages[regs->int_no], alert_color, 16, 2);
    } else {
        vga_print_sentence("KERNEL PANIC: Unknown Exception", alert_color, 2, 2);
    }

    vga_print_sentence("INT NO: ", alert_color, 2, 4);
    vga_print_hex(regs->int_no, alert_color, 10, 4);

    vga_print_sentence("ERROR:  ", alert_color, 2, 5);
    vga_print_hex(regs->err_code, alert_color, 10, 5);

    vga_print_sentence("EIP:    ", alert_color, 2, 6);
    vga_print_hex(regs->eip, alert_color, 10, 6);

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
