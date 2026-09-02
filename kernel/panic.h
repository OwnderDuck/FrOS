#ifndef PANIC_H
#define PANIC_H

#include "idt.h"
#include "common/type.h"
extern const char* exceptionNames[];
#define EXCEPTION_COUNT (sizeof(exceptionNames) / sizeof(const char*))
void printRegLine(char* name,uint64_t value,int* y);
void exceptionHandler(InterruptFrame *frame);
void panic(const char* message,InterruptFrame* frame);

#endif //PANIC_H
