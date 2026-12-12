#ifndef IDT_H
#define IDT_H

#include "klib/stdint.h"

/*
    Name	           | Description
    -------------------|---------------------------------
    offset high	       | The 16 highest bits of the 32 bit address in the segment.
    offset low	       | The 16 lowest bits of the 32 bits address in the segment.
    p	               | If the handler is present in memory or not (1 = present, 0 = not present).
    DPL	               | Descriptor Privilige Level, the privilege level the handler can be called from (0, 1, 2, 3).
    D	               | Size of gate, (1 = 32 bits, 0 = 16 bits).
    segment selector   | The offset in the GDT.
    r	               | Reserved.
 */

struct idt_entry {
    uint16_t offset_low;
    uint16_t segment_selector;

    uint8_t reserved;
    uint8_t attributes;

    uint16_t offset_high;
} __attribute__((packed));

#define IDT_ENTRIES 256

extern struct idt_entry idt[IDT_ENTRIES];

void idt_set_gate(uint8_t interrupt, uint32_t handler);

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

void idt_init(void);

#endif