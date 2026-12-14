#include "idt.h"

struct idt_entry idt[IDT_ENTRIES];
struct idt_ptr idtr;

extern void keyboard_handler(void);
extern void isr0(void);

void idt_set_gate(uint8_t interrupt, uint32_t handler){
    idt[interrupt].offset_low = handler & 0xFFFF;
    idt[interrupt].segment_selector = 0x08;
    idt[interrupt].reserved = 0;
    idt[interrupt].attributes = 0x8E;
    idt[interrupt].offset_high = (handler >> 16) & 0xFFFF;
}

void load_idt(const struct idt_ptr *idtr_ptr){
    asm volatile("lidt %0" :: "m" (*idtr_ptr));
}

void idt_init(void) {
    idtr.limit = sizeof(idt) - 1;
    idtr.base = (uint32_t)&idt[0];

    //idt_set_gate(0, (uint32_t)isr0);
    idt_set_gate(33, (uint32_t)keyboard_handler);
    
    load_idt(&idtr);
}