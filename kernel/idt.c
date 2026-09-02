#include "idt.h"

#include "panic.h"
#include "driver/screen.h"

static IDTEntry idt[256];
static IDTPtr idtPtr;
extern uint64_t interruptStubs[256];

void setIdtGate(uint8_t vector,uint64_t handler) {
    uint16_t cs;

    __asm__ volatile (
        "mov %%cs, %0"
        : "=r"(cs)
    );

    idt[vector].offsetLow =handler&0xFFFF;
    idt[vector].selector  =cs;
    idt[vector].ist       =0;
    idt[vector].typeAttr  =0x8E;
    idt[vector].offsetMid =(handler>>16)&0xFFFF;
    idt[vector].offsetHigh=(handler>>32)&0xFFFFFFFF;
    idt[vector].zero      =0;
}
void idtInit() {
    for (int i=0;i<256;i++) {
        setIdtGate(i,interruptStubs[i]);
    }
    idtPtr.limit = sizeof(idt)-1;
    idtPtr.base = (uint64_t)&idt;
    __asm__ volatile("lidt %0" : : "m"(idtPtr));
}
void irqHandler(InterruptFrame* frame) {

    if (frame->int_no<32) {
        exceptionHandler(frame);
    }
    if (frame->int_no==33) {
        uint8_t scancode;
        __asm__ volatile("inb $0x60, %0" : "=a"(scancode));
        //keyboard
    }
    if (frame->int_no>=32 && frame->int_no<=47) {
        if (frame->int_no>=40) __asm__ volatile("outb %%al, $0xA0" : : "a"(0x20));
        __asm__ volatile("outb %%al, $0x20" : : "a"(0x20));
    }
}