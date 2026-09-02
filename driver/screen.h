#ifndef SCREEN_H
#define SCREEN_H

#include "common/type.h"
void drawPixel(uint32_t x,uint32_t y,uint32_t color);
void clearScreen(uint32_t color);
void drawChar(uint32_t x,uint32_t y,char c,uint32_t fgColor,uint32_t bgColor);
void drawString(uint32_t x,uint32_t y,const char* s,uint32_t fgColor,uint32_t bgColor);
void drawLine(int x0,int y0,int x1,int y1,uint32_t color);
void drawRectangle(int x0,int y0,int x1,int y1,uint32_t color);
void drawRotatingTesseract(int screenWidth,int screenHeight,float angle);
#endif //SCREEN_H