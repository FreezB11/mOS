#include "vga.h"
#include "io.h"

char *fb = (char *)0xB8000;

void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0xFF);
}

int write(char *buf, unsigned int len)
{
    unsigned int i = 0;

    while (len--) {
        fb[i * 2] = buf[i];
        fb[i * 2 + 1] = 0x28;

        i++;
        fb_move_cursor(i);
    }

    return 0;
}
