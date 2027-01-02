#include <common.h>

void func_80222428(void);
void func_80222428(void) {}

void func_8022242c(void);
void func_8022242c(void) {}

void func_80222430(void);
void func_80222430(void) {}

s32 func_80222434(u8 *evt);
s32 func_80222434(u8 *evt) {
    *(void **)(*(u8 **)(evt + 0x168) + 0x69c) = (void *)func_8022242c;
    *(void **)(*(u8 **)(evt + 0x168) + 0x6a0) = (void *)func_80222430;
    return 2;
}
