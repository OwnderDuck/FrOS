#include "common/type.h"
#include "common/math.h"
#include "driver/screen.h"
#include "app/console.h"
#include "app/tty.h"
#include "idt.h"
#include "panic.h"
#include "pic.h"

static BootInfo bootInfo;
BootInfo *gInfo=&bootInfo;

extern Cell ttyCells[];
int _fltused=0;

void kernelMain(BootInfo* bInfo) {
    *gInfo=*bInfo;
    idtInit();
    picInit();

    uint8_t dummy;
    __asm__ volatile("inb $0x60, %0" : "=a"(dummy));
    __asm__ volatile("sti");

    float angle=0.0f;
    while(1) {
        drawRotatingTesseract(gInfo->width,gInfo->height,angle);
        angle+=0.05;
        __asm__("hlt");
    }
}