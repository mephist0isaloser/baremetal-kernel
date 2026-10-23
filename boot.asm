; Multiboot header constants for QEMU/GRUB
MBALIGN     equ  1 << 0
MEMINFO     equ  1 << 1
FLAGS       equ  MBALIGN | MEMINFO
MAGIC       equ  0x1BADB002
CHECKSUM    equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384                     ; Reserve 16 KB for the stack
stack_top:

section .text
global _start
extern kmain

_start:
    ; Point ESP to our custom stack
    mov esp, stack_top

    ; Enter our freestanding C kernel
    call kmain

    ; Halt the CPU if kmain returns
    cli
.hang:
    hlt
    jmp .hang
