#include "klib/stdint.h"
#include "io.h"
#include "pic.h"
#include "vga.h"

/* US layout. Position in the array = scancode. 0 = ignore. */
static const char keymap[128] = {
    0,    0,   '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', 0,
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0, 'a', 's',
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm', ',', '.', '/', 0,   '*', 0,   ' '
};

void keyboard_handler_c(void){
    uint8_t scancode = inb(0x60);

    if(!(scancode & 0x80)){
        char c = keymap[scancode];
        if(c) putc(c);
    }

    pic_send_eoi(1);
}

void divide_error_c(void){
    write("Exception: divide by zero", 25);

    while(1){
        asm volatile("cli; hlt");
    }
}