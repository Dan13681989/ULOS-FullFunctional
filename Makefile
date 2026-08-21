ASM = nasm
CC = gcc
LD = ld
GRUB_MKRESCUE = grub-mkrescue
QEMU = qemu-system-i386

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -Wall -Wextra -O2
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T src/linker.ld

BUILD_DIR = build
ISO_DIR = iso

KERNEL_BIN = $(BUILD_DIR)/kernel.bin
ISO_IMAGE = $(BUILD_DIR)/ulos.iso

OBJS = $(BUILD_DIR)/boot.o \
       $(BUILD_DIR)/kernel.o \
       $(BUILD_DIR)/console.o \
       $(BUILD_DIR)/idt.o \
       $(BUILD_DIR)/pic.o \
       $(BUILD_DIR)/isr.o \
       $(BUILD_DIR)/timer.o \
       $(BUILD_DIR)/keyboard.o \
       $(BUILD_DIR)/scheduler.o \
       $(BUILD_DIR)/paging.o \
       $(BUILD_DIR)/heap.o \
       $(BUILD_DIR)/shell.o \
       $(BUILD_DIR)/bci.o \
       $(BUILD_DIR)/quantum.o \
       $(BUILD_DIR)/interrupts.o

all: $(ISO_IMAGE)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/boot.o: src/boot.s | $(BUILD_DIR)
	$(ASM) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/interrupts.o: src/interrupts.s | $(BUILD_DIR)
	$(ASM) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(KERNEL_BIN): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

$(ISO_IMAGE): $(KERNEL_BIN)
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/
	$(GRUB_MKRESCUE) -o $@ $(ISO_DIR)

run: $(ISO_IMAGE)
	$(QEMU) -cdrom $(ISO_IMAGE) -m 128M

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ISO_DIR)/boot/kernel.bin

.PHONY: all clean run
