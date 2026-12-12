
BUILD   := build
ISO_DIR := $(BUILD)/iso

# Source files
C_SRCS   := $(shell find kernel klib -name '*.c')
ASM_SRCS := $(shell find boot kernel -name '*.s')

# Keep C and assembly objects separate.
C_OBJS   := $(patsubst %.c,$(BUILD)/%.o,$(C_SRCS))
ASM_OBJS := $(patsubst %.s,$(BUILD)/asm/%.o,$(ASM_SRCS))

OBJS := $(C_OBJS) $(ASM_OBJS)

CC  := gcc
LD  := ld
ASM := nasm

CFLAGS := -m32 -nostdlib -nostdinc -fno-builtin \
          -fno-stack-protector -nostartfiles -nodefaultlibs \
          -fno-pic -fno-pie -mno-sse -mno-sse2 \
          -Wall -Wextra -Werror -I.

LDFLAGS := -T link.ld -melf_i386
ASFLAGS := -f elf

.PHONY: all clean run iso

all: $(BUILD)/kernel.elf

# Link kernel
$(BUILD)/kernel.elf: $(OBJS)
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) $^ -o $@

# Compile C files
$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble NASM files
$(BUILD)/asm/%.o: %.s
	@mkdir -p $(@D)
	$(ASM) $(ASFLAGS) $< -o $@

# Generate bootable ISO
$(BUILD)/os.iso: $(BUILD)/kernel.elf
	mkdir -p $(ISO_DIR)/boot/grub
	cp $< $(ISO_DIR)/boot/kernel.elf
	cp boot/grub/menu.lst $(ISO_DIR)/boot/grub/
	cp boot/grub/stage2_eltorito $(ISO_DIR)/boot/grub/
	mkisofs -R \
	    -b boot/grub/stage2_eltorito \
	    -no-emul-boot \
	    -boot-load-size 4 \
	    -A mOS \
	    -input-charset utf8 \
	    -quiet \
	    -boot-info-table \
	    -o $@ \
	    $(ISO_DIR)

iso: $(BUILD)/os.iso

# Run in QEMU
run: $(BUILD)/os.iso
	qemu-system-i386 -cdrom $< -boot d -m 512M -no-reboot -no-shutdown

# Clean generated files
clean:
	rm -rf $(BUILD)
