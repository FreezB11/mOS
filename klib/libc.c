#include "libc.h"

void *memset(void *ptr, int value, unsigned int num) {
    unsigned char *p = ptr;

    while (num--) {
        *p++ = (unsigned char)value;
    }

    return ptr;
}