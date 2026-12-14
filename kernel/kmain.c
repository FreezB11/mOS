#include "klib/libc.h"
#include "pic.h"
#include "vga.h"
#include "gdt.h"
#include "idt.h"

// char* fb = (char *)0xB8000;
/*
    Index	Offset	Name	            Address range	            Type	DPL
     0	    0x00	null descriptor			
     1	    0x08	kernel code segment	0x00000000 - 0xFFFFFFFF	    RX	    PL0
     2	    0x10	kernel data segment	0x00000000 - 0xFFFFFFFF	    RW	    PL0
 */

void kmain(){
    fb[0] = 'A';
    fb[1] = 0x28;
    char buf[18] = "welcom to kmain()";
    write(buf, 18);

    asm volatile("cli");
    gdt_init();
    idt_init(); 
    pic_remap();
    pic_clear_mask(1);
    asm volatile("sti");

    volatile int one = 1;
    volatile int zero = 0;
    volatile int x = one / zero;
    (void)x;
    
    while(1){
        asm volatile("hlt");
    }
}