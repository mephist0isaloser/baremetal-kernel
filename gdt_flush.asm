global gdt_flush

section .text
gdt_flush:
    mov eax, [esp + 4]     ; Load the &gp address passed from gdt_init()
    lgdt [eax]             ; Tell CPU GDTR to point to our new table

    ; Reload Data Segments with selector 0x10 (Entry 2)
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Reload Code Segment with selector 0x08 (Entry 1) via far jump
    jmp 0x08:.reload_cs

.reload_cs:
    ret
