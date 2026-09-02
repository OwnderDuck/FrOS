#include "common/type.h"
#include "tool.h"
char* toString(uint64_t x,uint32_t base) {
    static char buf[65];
    const char* digits="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i=64;
    buf[i]='\0';
    if (x==0) {
        buf[--i]='0';
        return &buf[i];
    }
    while (x) {
        buf[--i]=digits[x%base];
        x/=base;
    }
    return &buf[i];
}
char* toHexString(uint64_t x) {
    static char buf[19];
    const char* digits="0123456789ABCDEF";
    buf[0]='0';
    buf[1]='x';
    int i=18;
    buf[i]='\0';
    if (x==0) {
        buf[--i]='0';
    } else {
        while (x) {
            buf[--i]=digits[x&0xF];
            x>>=4;
        }
    }
    int j=2;
    while (buf[i]) {
        buf[j++]=buf[i++];
    }
    buf[j]='\0';
    return buf;
}