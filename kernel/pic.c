#include "common/type.h"
#include "pic.h"
void picInit() {
    // ICW1
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x11), "d"(PIC1_COMMAND));
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x11), "d"(PIC2_COMMAND));
    // ICW2
    __asm__ volatile("outb %%al, %%dx" : : "a"(PIC1_OFFSET), "d"(PIC1_DATA));
    __asm__ volatile("outb %%al, %%dx" : : "a"(PIC2_OFFSET), "d"(PIC2_DATA));
    // ICW3
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x04), "d"(PIC1_DATA));
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x02), "d"(PIC2_DATA));
    // ICW4
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x01), "d"(PIC1_DATA));
    __asm__ volatile("outb %%al, %%dx" : : "a"(0x01), "d"(PIC2_DATA));
    // IMR
    __asm__ volatile("outb %%al, %%dx" : : "a"((uint8_t)0xFC), "d"((uint16_t)PIC1_DATA));
    __asm__ volatile("outb %%al, %%dx" : : "a"((uint8_t)0xFF), "d"((uint16_t)PIC2_DATA));
}
