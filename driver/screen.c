#include "screen.h"
#include "common/type.h"
#include "resource/font_8x16.c"
extern BootInfo* gInfo;
void drawPixel(uint32_t x,uint32_t y,uint32_t color) {
    if (x>=gInfo->width||y>=gInfo->height) {return;}
    gInfo->fbBase[y*gInfo->pps+x]=color;
}
void clearScreen(uint32_t color) {
    for (int y=0;y<gInfo->height;y++) {
        for (int x=0;x<gInfo->width;x++) {
            gInfo->fbBase[y*gInfo->pps+x]=color;
        }
    }
}
void drawChar(uint32_t x,uint32_t y,char c,uint32_t fgColor,uint32_t bgColor) {
    for (int i=0;i<16;i++) {
        for (int j=0;j<8;j++) {
            if ((font_8x16[(unsigned char)c*16+i]>>(7-j))&1) {
                drawPixel(x+j,y+i,fgColor);
            } else {
                drawPixel(x+j,y+i,bgColor);
            }
        }
    }
}
void drawString(uint32_t x,uint32_t y,char* s,uint32_t fgColor,uint32_t bgColor) {
    for (int i=0;s[i]!='\0';i++) {
        drawChar(x+i*8,y,s[i],fgColor,bgColor);
    }
}