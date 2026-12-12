
#include "pic.h"
#include "io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

// Small delay for legacy PIC I/O operations.
static void io_wait(void) {
    outb(0x80, 0);
}

void pic_remap(void) {
    // Save the existing interrupt masks.
    uint8_t master_mask = inb(PIC1_DATA);
    uint8_t slave_mask  = inb(PIC2_DATA);

    // Begin initialization sequence.
    outb(PIC1_COMMAND, 0x11);
    io_wait();
    outb(PIC2_COMMAND, 0x11);
    io_wait();

    // Remap master to vectors 32-39.
    outb(PIC1_DATA, 0x20);
    io_wait();

    // Remap slave to vectors 40-47.
    outb(PIC2_DATA, 0x28);
    io_wait();

    // Tell master that slave is connected to IRQ2.
    outb(PIC1_DATA, 0x04);
    io_wait();

    // Tell slave its cascade identity.
    outb(PIC2_DATA, 0x02);
    io_wait();

    // Set 8086 mode.
    outb(PIC1_DATA, 0x01);
    io_wait();
    outb(PIC2_DATA, 0x01);
    io_wait();

    // Restore original masks.
    outb(PIC1_DATA, master_mask);
    outb(PIC2_DATA, slave_mask);
}

void pic_send_eoi(uint8_t irq) {
    // Slave IRQs must acknowledge both PICs.
    if (irq >= 8) {
        outb(PIC2_COMMAND, 0x20);
    }

    outb(PIC1_COMMAND, 0x20);
}

void pic_clear_mask(uint8_t irq) {
    uint16_t port;

    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }

    uint8_t mask = inb(port);
    mask &= ~(1 << irq);

    outb(port, mask);
}
