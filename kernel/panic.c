#include "panic.h"
#include "idt.h"
#include "common/tool.h"
#include "driver/screen.h"
#include "common/type.h"
const char *exceptionNames[] = {
    "Division By Zero",                 // 0
    "Debug",                            // 1
    "Non-Maskable Interrupt",           // 2
    "Breakpoint",                       // 3
    "Overflow",                         // 4
    "Bound Range Exceeded",             // 5
    "Invalid Opcode",                   // 6
    "Device Not Available",             // 7
    "Double Fault",                     // 8
    "Coprocessor Segment Overrun",      // 9
    "Invalid TSS",                      // 10
    "Segment Not Present",              // 11
    "Stack-Segment Fault",              // 12
    "General Protection Fault",         // 13
    "Page Fault",                       // 14
    "Reserved",                         // 15
    "x87 Floating-Point Exception",     // 16
    "Alignment Check",                  // 17
    "Machine Check",                    // 18
    "SIMD Floating-Point Exception",    // 19
    "Virtualization Exception",         // 20
    "Control Protection Exception",     // 21
};
static void printRegLine(char* name,uint64_t value,int* y) {
    drawString(10,*y,name,0x00AAAAAA,0x00000000);
    drawString(100,*y,toHexString(value),0x00FFAA00,0x00000000);
    *y+=20;
}
void exceptionHandler(InterruptFrame* frame) {
    __asm__ volatile("cli");
    clearScreen(BLACK);
    drawString(10,10,"!!! KERNEL EXCEPTION !!!",0x00FF0000,0x00000000);
    const char* name="Unknown Exception";
    if (frame->int_no<EXCEPTION_COUNT) {name=exceptionNames[frame->int_no];}
    drawString(10,30,name,WHITE, BLACK);
    drawString(10,50,"Error Code:",0x00CCCCCC,0x00000000);
    drawString(150,50,toHexString(frame->error_code),0x00FFAA00,0x00000000);
    if (frame->int_no==14) {
        uint64_t cr2;
        __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
        drawString(10,70,"CR2 (fault addr):",0x00CCCCCC,0x00000000);
        drawString(180,70,toHexString(cr2),0x00FFAA00,0x00000000);
    }
    int y=90;
    printRegLine("RAX",frame->rax,&y);
    printRegLine("RCX",frame->rcx,&y);
    printRegLine("RDX",frame->rdx,&y);
    printRegLine("RBX",frame->rbx,&y);
    printRegLine("RSP",frame->rsp,&y);
    printRegLine("RBP",frame->rbp,&y);
    printRegLine("RSI",frame->rsi,&y);
    printRegLine("RDI",frame->rdi,&y);
    printRegLine("R8" ,frame->r8, &y);
    printRegLine("R9" ,frame->r9, &y);
    printRegLine("R10",frame->r10,&y);
    printRegLine("R11",frame->r11,&y);
    printRegLine("R12",frame->r12,&y);
    printRegLine("R13",frame->r13,&y);
    printRegLine("R14",frame->r14,&y);
    printRegLine("R15",frame->r15,&y);
    printRegLine("RIP",frame->rip,&y);
    printRegLine("CS" ,frame->cs, &y);
    printRegLine("RFLAGS",frame->rflags,&y);
    printRegLine("SS" ,frame->ss, &y);
    while (1) {
        __asm__ volatile("hlt");
    }
}
__attribute__((noreturn))
void panic(const char* message,InterruptFrame* frame) {
    __asm__ volatile("cli");
    clearScreen(0x00000000);
    drawString(10,10,"KERNEL PANIC",0x00FF0000,0x00000000);
    if (message != NULL) {drawString(10,30,message,0x00FFFFFF,0x00000000);}
    if (frame != NULL) {
        int y=50;
        drawString(10,y,"Register dump:",0x00CCCCCC,0x00000000);
        y+=20;
        printRegLine("RAX",frame->rax,&y);
        printRegLine("RCX",frame->rcx,&y);
        printRegLine("RDX",frame->rdx,&y);
        printRegLine("RBX",frame->rbx,&y);
        printRegLine("RSP",frame->rsp,&y);
        printRegLine("RBP",frame->rbp,&y);
        printRegLine("RSI",frame->rsi,&y);
        printRegLine("RDI",frame->rdi,&y);
        printRegLine("R8" ,frame->r8, &y);
        printRegLine("R9" ,frame->r9, &y);
        printRegLine("R10",frame->r10,&y);
        printRegLine("R11",frame->r11,&y);
        printRegLine("R12",frame->r12,&y);
        printRegLine("R13",frame->r13,&y);
        printRegLine("R14",frame->r14,&y);
        printRegLine("R15",frame->r15,&y);
        printRegLine("RIP",frame->rip,&y);
        printRegLine("CS" ,frame->cs, &y);
        printRegLine("RFLAGS",frame->rflags,&y);
        printRegLine("SS" ,frame->ss, &y);
    }
    while (1) {
        __asm__ volatile("hlt");
    }
    __builtin_unreachable();
}