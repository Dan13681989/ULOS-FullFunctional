ASM = nasm
CC = gcc
LD = ld
GRUB_MKRESCUE = grub-mkrescue
QEMU = qemu-system-i386

CFLAGS = -g -m32 -ffreestanding -fno-pie -fno-stack-protector -Wall -Wextra -O2
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T src/linker.ld

BUILD_DIR = build
ISO_DIR = iso

KERNEL_BIN = $(BUILD_DIR)/kernel.bin
ISO_IMAGE = $(BUILD_DIR)/ulos.iso

OBJS = $(BUILD_DIR)/boot.o \
       $(BUILD_DIR)/kernel.o \
       $(BUILD_DIR)/console.o \
       $(BUILD_DIR)/heap.o \
       $(BUILD_DIR)/keyboard.o \
       $(BUILD_DIR)/scheduler.o \
       $(BUILD_DIR)/shell.o \
       $(BUILD_DIR)/bci.o \
       $(BUILD_DIR)/quantum.o

all: $(ISO_IMAGE)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/boot.o: src/boot.s | $(BUILD_DIR)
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

TEST_BIN = $(BUILD_DIR)/test_heap

$(TEST_BIN): tests/test_heap.c src/heap.c
	@mkdir -p $(BUILD_DIR)
	$(CC) -Wall -Wextra -Isrc -DHEAP_HOST_TEST tests/test_heap.c src/heap.c -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

.PHONY: test

run-docker: $(ISO_IMAGE)
	docker run --rm -it -v "$(PWD)":/workspace ulos \
	  qemu-system-i386 -cdrom $(ISO_IMAGE) -m 128M -display curses

.PHONY: run-docker

debug: $(KERNEL_BIN)
	$(QEMU) -kernel $(KERNEL_BIN) -m 128M -s -S -display curses -serial stdio

.PHONY: debug

debug: $(KERNEL_BIN)
	$(QEMU) -kernel $(KERNEL_BIN) -m 128M -s -S -display curses -serial stdio

.PHONY: debug

debug: $(KERNEL_BIN)
	$(QEMU) -kernel $(KERNEL_BIN) -m 128M -s -S -display curses -serial stdio

.PHONY: debug
