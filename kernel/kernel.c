#include "common/type.h"
#include "driver/screen.h"
BootInfo* gInfo;
void kernelMain(BootInfo* bInfo) {
    gInfo=bInfo;
    clearScreen(0x00000000);
    drawString(0,0,"Hello! This is FrOS.",0x00ffffff,0x00000000);
}