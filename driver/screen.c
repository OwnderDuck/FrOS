#include "screen.h"
#include "common/type.h"
#include "common/math.h"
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
void drawString(uint32_t x,uint32_t y,const char* s,uint32_t fgColor,uint32_t bgColor) {
    for (int i=0;s[i]!='\0';i++) {
        drawChar(x+i*8,y,s[i],fgColor,bgColor);
    }
}
void drawLine(int x0,int y0,int x1,int y1,uint32_t color) {
    int dx=abs(x1-x0);
    int sx=x0<x1?1:-1;
    int dy=-abs(y1-y0);
    int sy=y0<y1?1:-1;
    int err=dx+dy;
    while (1) {
        drawPixel(x0,y0,color);
        if (x0==x1&&y0==y1) {break;}
        int e2=2*err;
        if (e2>=dy) {
            err+=dy;
            x0+=sx;
        }
        if (e2<=dx) {
            err+=dx;
            y0+=sy;
        }
    }
}
void drawRectangle(int x0,int y0,int x1,int y1,uint32_t color) {
    if (x0>x1) {x0^=x1;x1^=x0;x0^=x1;}
    if (y0>y1) {y0^=y1;y1^=y0;y0^=y1;}
    for (int y=y0;y<y1;y++) {
        for (int x=x0;x<x1;x++) {
            drawPixel(x,y,color);
        }
    }
}

void drawRotatingTesseract(int screenWidth,int screenHeight,float angle){
    typedef struct {
        float x;
        float y;
        float z;
        float w;
    } Vec4;
    typedef struct {
        int x;
        int y;
    } Point2D;
    Vec4 vertices[16];
    Point2D projected[16];
    /*
     * bit 0 -> X
     * bit 1 -> Y
     * bit 2 -> Z
     * bit 3 -> W
     */
    for (int i=0;i<16;i++) {
        vertices[i].x=(i&1)?1.0f:-1.0f;
        vertices[i].y=(i&2)?1.0f:-1.0f;
        vertices[i].z=(i&4)?1.0f:-1.0f;
        vertices[i].w=(i&8)?1.0f:-1.0f;
    }

    float angleXW=angle*1.000f;
    float angleYW=angle*0.618f;
    float angleZW=angle*0.382f;
    float angleXY=angle*0.236f;
    float angleXZ=angle*0.146f;
    float angleYZ=angle*0.090f;

    float sxw=sin(angleXW);
    float cxw=cos(angleXW);
    float syw=sin(angleYW);
    float cyw=cos(angleYW);
    float szw=sin(angleZW);
    float czw=cos(angleZW);
    float sxy=sin(angleXY);
    float cxy=cos(angleXY);
    float sxz=sin(angleXZ);
    float cxz=cos(angleXZ);
    float syz=sin(angleYZ);
    float cyz=cos(angleYZ);
    for (int i=0;i<16;i++) {
        Vec4 p=vertices[i];

        float x=p.x*cxw-p.w*sxw;
        float w=p.x*sxw+p.w*cxw;
        p.x=x;
        p.w=w;

        float y=p.y*cyw-p.w*syw;
        w=p.y*syw+p.w*cyw;
        p.y=y;
        p.w=w;

        float z=p.z*czw-p.w*szw;
        w=p.z*szw+p.w*czw;
        p.z=z;
        p.w=w;

        x=p.x*cxy-p.y*sxy;
        y=p.x*sxy+p.y*cxy;
        p.x=x;
        p.y=y;

        x=p.x*cxz-p.z*sxz;
        z=p.x*sxz+p.z*cxz;
        p.x=x;
        p.z=z;

        y=p.y*cyz-p.z*syz;
        z=p.y*syz+p.z*cyz;
        p.y=y;
        p.z=z;

        float distance4D=4.0f;
        float denominator=distance4D-p.w;
        if (denominator<0.1f) {denominator=0.1f;}
        float perspective4D=distance4D/denominator;

        float x3=p.x*perspective4D;
        float y3=p.y*perspective4D;
        float z3=p.z*perspective4D;
        z3+=6.0f;

        float focalLength = 300.0f;
        if (z3<0.1f) {z3=0.1f;}

        projected[i].x=screenWidth/2+(int)(x3*focalLength/z3);
        projected[i].y=screenHeight/2-(int)(y3*focalLength/z3);
    }
    for (int i=0;i<16;i++) {
        for (int bit=0;bit<4;bit++) {
            int j=i^(1<<bit);
            if (i<j) {
                drawRectangle(projected[i].x+((projected[i].x>projected[j].x)?50:-50),projected[i].y+((projected[i].y>projected[j].y)?50:-50),projected[j].x+((projected[j].x>projected[i].x)?50:-50),projected[j].y+((projected[j].y>projected[i].y)?50:-50),BLACK);
            }}}
    for (int i=0;i<16;i++) {
        for (int bit=0;bit<4;bit++) {
            int j=i^(1<<bit);
            if (i<j) {
                drawLine(projected[i].x,projected[i].y,projected[j].x,projected[j].y,WHITE);
            }}}
}