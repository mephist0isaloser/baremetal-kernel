CC      = i686-linux-gnu-gcc
AS      = nasm
LD      = i686-linux-gnu-ld
QEMU    = qemu-system-i386

CFLAGS  = -c -std=gnu99 -ffreestanding -O2 -Wall -Wextra
ASFLAGS = -f elf32
LDFLAGS = -T linker.ld -nostdlib

OBJS    = boot.o gdt_flush.o interrupt.o gdt.o idt.o isr.o pic.o kernel.o timer.o

all: mykernel.bin

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

mykernel.bin: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

run: mykernel.bin
	$(QEMU) -kernel mykernel.bin -display default,show-cursor=on

clean:
	rm -f $(OBJS) mykernel.bin
