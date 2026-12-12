#include "io.h"
#include "pic.h"
#include "vga.h"

void keyboard_handler_c(void){
    // uint8_t scancode;
    // scancode = inb(0x60);
    (void)inb(0x60);
    write("K", 1);
    // process keyboard scancode here

    pic_send_eoi(1);
}