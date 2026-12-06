BUILD   := build
ISO_DIR := $(BUILD)/iso

C_SRCS := $(shell find kernel klib -name '*.c')
ASM_SRCS := $(shell find boot kernel -name '*.s')

OBJS := $(patsubst %.c,$(BUILD)/%.o,$(C_SRCS)) \
        $(patsubst %.s,$(BUILD)/%.o,$(ASM_SRCS))
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
		 -nostartfiles -nodefaultlibs -fno-pic -fno-pie -mno-sse -mno-sse2 -Wall -Wextra -Werror\
		 -I.
LDFLAGS = -T link.ld -melf_i386
ASM = nasm
ASFLAGS = -f elf
	
.PHONY: all clean run iso
	
all: $(BUILD)/kernel.elf

$(BUILD)/kernel.elf: $(OBJS)
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	@mkdir -p $(@D)
	$(ASM) $(ASFLAGS) $< -o $@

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

run: $(BUILD)/os.iso
	qemu-system-i386 -cdrom $< -boot d -m 512M -no-reboot -no-shutdown

clean:
	rm -rf $(BUILD)