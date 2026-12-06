.PHONY: all

all:
	nasm -f elf32 loader.s -o loader.o
	ld -T link.ld -m elf_i386 loader.o -o kernel.elf
	cp kernel.elf iso/boot/
	mkisofs -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso
	qemu-system-i386 \
		-cdrom os.iso \
		-boot d \
		-m 512M \
		-no-reboot \
		-no-shutdown