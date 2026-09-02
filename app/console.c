#include "common/type.h"
#include "app/tty.h"
#include "driver/screen.h"

void render(Cell* cells,uint32_t x,uint32_t y) {
    for (int i=0;i<25;i++) {
        for(int j=0;j<80;j++) {
            drawChar(j*8+y,i*16+x,cells[i*80+j].codePoint,cells[i*25+j].fgColor,cells[i*25+j].bgColor);
        }
    }
}
