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