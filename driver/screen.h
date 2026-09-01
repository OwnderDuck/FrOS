#ifndef SCREEN_H
#define SCREEN_H

#include "common/type.h"
extern BootInfo* gInfo;
void drawPixel(uint32_t x,uint32_t y,uint32_t color);
void clearScreen(uint32_t color);
void drawChar(uint32_t x,uint32_t y,char c,uint32_t fgColor,uint32_t bgColor);
void drawString(uint32_t x,uint32_t y,char* s,uint32_t fgColor,uint32_t bgColor);
#endif //SCREEN_H