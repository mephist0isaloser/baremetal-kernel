# 1. Toolchain Definitions
CC      = gcc
AS      = nasm
LD      = ld

# Native Windows QEMU path accessed via WSL
QEMU    = "/mnt/c/Program Files/qemu/qemu-system-i386.exe"

# 2. Build Flags
CFLAGS  = -m32 -c -std=gnu99 -ffreestanding -O2 -Wall -Wextra
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

# 3. Object Files Needed for Linking (idt_load.o removed)
OBJS = boot.o gdt_flush.o interrupt.o gdt.o idt.o isr.o kernel.o

# Default Target
all: mykernel.bin

# Pattern Rule: Compile .c to .o
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Pattern Rule: Assemble .asm to .o
%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

# Linker Rule: Combine object files into bare-metal binary
mykernel.bin: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

# Run Rule: Boot kernel via Windows QEMU
run: mykernel.bin
	$(QEMU) -kernel mykernel.bin -display default,show-cursor=on

# Clean Rule: Delete generated artifacts
clean:
	rm -f $(OBJS) mykernel.bin
