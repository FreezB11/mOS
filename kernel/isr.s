global keyboard_handler

extern keyboard_handler_c

keyboard_handler:
    pusha
    cld
    call keyboard_handler_c
    popa
    iretd

global isr0
extern divide_error_c

isr0:
    cld
    call divide_error_c ; never return