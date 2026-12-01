[bits 32]

global idt_load
global isr_common_stub
global irq_common_stub

; Macro for CPU exceptions that do NOT push an error code
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
	push dword 0		; Dummy error code
	push dword %1		; Interrupt vector number
	jmp isr_common_stub
%endmacro

; Macro for CPU exceptions that DO push an error code
%macro ISR_ERRCODE 1
global isr%1
isr%1:
						; Hardware pushed an error code here automatically
	push dword %1		; Interrupt vector number
	jmp isr_common_stub
%endmacro

; Macro for Hardware IRQs (remapped to vectors 32-47)
; %1 = IRQ number (0-15)
; %2 = Remapped IDT vector (32-47)
%macro IRQ 2
global irq%1
irq%1:
	push dword %1		; Pushed into the 'err_code' slot of struct registers
	push dword %2		; Pushed into the 'int_no' slot of struct registers
	jmp irq_common_stub
%endmacro

section .text

; Loads the Interrupt Descriptor Table Register (IDTR)
idt_load:
	mov eax, [esp + 4]
	lidt [eax]
	ret

; --- 32 INTEL CPU EXCEPTION STUBS ---
ISR_NOERRCODE 0
ISR_NOERRCODE 1
ISR_NOERRCODE 2
ISR_NOERRCODE 3
ISR_NOERRCODE 4
ISR_NOERRCODE 5
ISR_NOERRCODE 6
ISR_NOERRCODE 7
ISR_ERRCODE   8			; Double Fault
ISR_NOERRCODE 9
ISR_ERRCODE   10		; Invalid TSS
ISR_ERRCODE   11		; Segment Not Present
ISR_ERRCODE   12		; Stack Fault
ISR_ERRCODE   13		; General Protection Fault
ISR_ERRCODE   14		; Page Fault
ISR_NOERRCODE 15
ISR_NOERRCODE 16
ISR_ERRCODE   17		; Alignment Check
ISR_NOERRCODE 18
ISR_NOERRCODE 19
ISR_NOERRCODE 20
ISR_ERRCODE   21		; Control Protection
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_ERRCODE   29		; VMM Communication Exception
ISR_ERRCODE   30		; Security Exception
ISR_NOERRCODE 31

; --- 16 HARDWARE IRQ STUBS (8259 PIC) ---
IRQ 0, 32
IRQ 1, 33
IRQ 2, 34
IRQ 3, 35
IRQ 4, 36
IRQ 5, 37
IRQ 6, 38
IRQ 7, 39
IRQ 8, 40
IRQ 9, 41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44
IRQ 13, 45
IRQ 14, 46
IRQ 15, 47

extern fault_handler
extern irq_handler

; Common stub for CPU Exceptions (0-31)
isr_common_stub:
	pusha

	mov ax, ds
	push eax

	mov ax, 0x10
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

	push esp
	call fault_handler
	add esp, 4

	pop eax
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

	popa
	add esp, 8
	iret

; Common stub for Hardware IRQs (32-47)
irq_common_stub:
	pusha

	mov ax, ds
	push eax

	mov ax, 0x10
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

	push esp
	call irq_handler
	add esp, 4

	pop eax
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

	popa
	add esp, 8
	iret
