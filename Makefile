CC ?= gcc
LD ?= ld
GRUB_FILE ?= grub-file
GRUB_MKRESCUE ?= grub-mkrescue

BUILD_DIR := build
ISO_ROOT := $(BUILD_DIR)/iso
KERNEL := $(BUILD_DIR)/nova-os.elf
ISO := $(BUILD_DIR)/nova-os.iso

CFLAGS := -m32 -std=c11 -O2 -Wall -Wextra -Werror -ffreestanding \
	-fno-pie -fno-stack-protector -fno-builtin
ASFLAGS := -m32 -ffreestanding -fno-pie
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

.PHONY: all clean check

all: $(ISO)

$(BUILD_DIR)/boot.o: src/boot.S
	mkdir -p $(BUILD_DIR)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/kernel.o: src/kernel.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(BUILD_DIR)/boot.o $(BUILD_DIR)/kernel.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD_DIR)/boot.o $(BUILD_DIR)/kernel.o

check: $(KERNEL)
	$(GRUB_FILE) --is-x86-multiboot $(KERNEL)

$(ISO): check grub/grub.cfg
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(KERNEL) $(ISO_ROOT)/boot/nova-os.elf
	cp grub/grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $@ $(ISO_ROOT)

clean:
	rm -rf $(BUILD_DIR)
