#ifndef TYPES_H
#define TYPES_H

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;
typedef signed char        int8_t;
typedef signed short       int16_t;
typedef signed int         int32_t;
typedef signed long long   int64_t;

typedef uint64_t           uintptr_t;
typedef uint64_t           size_t;

typedef struct {
    uint32_t* fbBase;
    uint32_t  width;
    uint32_t  height;
    uint32_t  pps;

    void* memoryMap;
    uint64_t mapSize;
    uint64_t descriptorSize;
} BootInfo;

#define NULL ((void*)0)
#define WHITE 0x00FFFFFF
#define BLACK 0x00000000
#define GRAY  0x00333333
#define RED   0x00FF0000
#define GREEN 0x0000FF00
#define BLUE  0x000000FF

#endif //TYPES_H