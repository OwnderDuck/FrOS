#ifndef IDT_H
#define IDT_H

#include "common/type.h"
#define IDT_INTERRUPT_GATE 0x8E
#define KERNEL_CODE_SELECTOR 0x08

typedef struct{
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t rbp;
    uint64_t rbx;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rax;

    uint64_t int_no;
    uint64_t error_code;

    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
}InterruptFrame;


typedef struct {
    uint16_t offsetLow;
    uint16_t selector;
    uint8_t  ist;
    uint8_t  typeAttr;
    uint16_t offsetMid;
    uint32_t offsetHigh;
    uint32_t zero;
} __attribute__((packed)) IDTEntry;

typedef struct {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) IDTPtr;

void setIdtGate(uint8_t vector,uint64_t handler);
void idtInit();

#endif //IDT_H
