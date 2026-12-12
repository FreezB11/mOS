#include "vga.h"
#include "io.h"

static unsigned short cursor = 0;

char *fb = (char *)0xB8000;

void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0xFF);
}

void putc(char c)
{
    if (c == '\n') {
        cursor += 80 - (cursor % 80);       /* start of next row */
    } else if (c == '\b') {
        if (cursor > 0) fb[--cursor * 2] = ' ';
    } else {
        fb[cursor * 2] = c;
        fb[cursor * 2 + 1] = 0x0F;          /* white on black */
        cursor++;
    }

    if (cursor >= 80 * 25) cursor = 0;      /* no scrolling yet */
    fb_move_cursor(cursor);
}

int write(char *buf, unsigned int len)
{
    for (unsigned int i = 0; i < len; i++) putc(buf[i]);
    return 0;
}