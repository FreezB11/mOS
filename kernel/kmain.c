#include "io.h"
#include "klib/libc.h"
/* The I/O ports */
#define FB_COMMAND_PORT         0x3D4
#define FB_DATA_PORT            0x3D5

/* The I/O port commands */
#define FB_HIGH_BYTE_COMMAND    14
#define FB_LOW_BYTE_COMMAND     15

/** fb_move_cursor:
*  Moves the cursor of the framebuffer to the given position
*
*  @param pos The new position of the cursor
*/
void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
}

char* fb = (char *)0xB8000;


int write(char *buf, unsigned int len){
    int i = 0;
    int j = 0;
    while(len--){
        // print one 
        fb[i] = buf[j];
        fb[i+1] = 0x28;
        // move cursor
        i+=2;
        j++;
        fb_move_cursor(i/2);
    }
    return 0;
}

void kmain(){
    fb[0] = 'A';
    fb[1] = 0x28;
    char buf[18] = "welcom to kmain()";
    write(buf, 18);
    
}