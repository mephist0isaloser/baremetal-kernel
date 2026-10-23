[bits 32]

global idt_load
global isr_common_stub

%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    push dword 0        ; Dummy error code
    push dword %1       ; Interrupt number
    jmp isr_common_stub
%endmacro

%macro ISR_ERRCODE 1
global isr%1
isr%1:
                        ; Hardware pushed an error code here automatically
    push dword %1       ; Interrupt number
    jmp isr_common_stub
%endmacro

section .text

idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret

ISR_NOERRCODE 0
ISR_NOERRCODE 1
ISR_NOERRCODE 2
ISR_NOERRCODE 3
ISR_NOERRCODE 4
ISR_NOERRCODE 5
ISR_NOERRCODE 6
ISR_NOERRCODE 7
ISR_ERRCODE   8         ; Double Fault[cite: 6]
ISR_NOERRCODE 9
ISR_ERRCODE   10        ; Invalid TSS[cite: 6]
ISR_ERRCODE   11        ; Segment Not Present[cite: 6]
ISR_ERRCODE   12        ; Stack Fault[cite: 6]
ISR_ERRCODE   13        ; General Protection Fault[cite: 6]
ISR_ERRCODE   14        ; Page Fault[cite: 6]
ISR_NOERRCODE 15
ISR_NOERRCODE 16
ISR_ERRCODE   17        ; Alignment Check[cite: 6]
ISR_NOERRCODE 18
ISR_NOERRCODE 19
ISR_NOERRCODE 20
ISR_ERRCODE   21        ; Control Protection[cite: 6]
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_ERRCODE   29        ; VMM Communication Exception[cite: 6]
ISR_ERRCODE   30        ; Security Exception[cite: 6]
ISR_NOERRCODE 31

extern fault_handler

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
