#include "gdt.h"

struct gdt_entry my_gdt_entries[3] = {
    // Null descriptor
    {
        .limit_low = 0,
        .base_low = 0,
        .base_middle = 0,
        .access = 0,
        .granularity = 0,
        .base_high = 0
    },

    // Kernel code segment
    {
        .limit_low = 0xFFFF,
        .base_low = 0,
        .base_middle = 0,
        .access = 0x9A,
        .granularity = 0xCF,
        .base_high = 0
    },

    // Kernel data segment
    {
        .limit_low = 0xFFFF,
        .base_low = 0,
        .base_middle = 0,
        .access = 0x92,
        .granularity = 0xCF,
        .base_high = 0
    }
};

void load_gdt(const struct gdtr *gdtr_ptr){
    asm volatile("lgdt %0" :: "m" (*gdtr_ptr));
}

struct gdtr my_gdtr = {
    .limit = sizeof(my_gdt_entries) - 1,
    .base = (uint32_t)my_gdt_entries
};

void gdt_init(void){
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