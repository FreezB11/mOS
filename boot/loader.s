global loader           ; the entry symbol for elf

MAGIC_NUMBER equ 0x1BADB002 ;magic number constant
FLAGS        equ 0x0   ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER
KERNEL_STACK_SIZE equ 4096

extern kmain

section .multiboot
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

section .text
loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE
    mov eax, 0xCAFEBABE
    ; prolly this should go here  lgdt [eax] but i dont what to do 
    call kmain

.loop:
    jmp .loop
    
section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE
    