#ifndef TTY_H
#define TTY_H

#include "common/type.h"
typedef struct {
    uint32_t codePoint;
    uint32_t fgColor;
    uint32_t bgColor;
    uint8_t  attrs;
    uint8_t  width;
} Cell;
typedef struct {
    uint8_t  x;
    uint8_t  y;
    uint32_t codePoint;
    uint32_t fgColor;
    uint32_t bgColor;
    uint8_t  attrs;
    uint8_t  width;
} Cursor;
#endif //TTY_H
