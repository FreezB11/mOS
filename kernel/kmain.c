#include "klib/libc.h"
#include "vga.h"
#include "gdt.h"

char* fb = (char *)0xB8000;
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

    struct gdtr my_gdtr = {
        .limit = sizeof(my_gdt_entries) - 1,
        .base = (uint32_t)my_gdt_entries
    };
    
    load_gdt(&my_gdtr);
    
    load_gdt(&my_gdtr);
    
    // Reload data segments
    asm volatile("mov $0x10, %%ax\n\t"
                 "mov %%ax, %%ds\n\t"
                 "mov %%ax, %%es\n\t"
                 "mov %%ax, %%ss\n\t"
                 : : : "ax");
    
    // Far jump to flush prefetch queue and update CS
    asm volatile("ljmp $0x08, $1f\n\t"
                 "1:\n\t" : : : "memory");   
    
}