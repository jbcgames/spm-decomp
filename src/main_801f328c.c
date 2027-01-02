#include <common.h>

void func_801f328c(void);
void func_801f328c(void) {}

void func_801f3290(void);
void func_801f3290(void) {}

void func_801f3294(void);
void func_801f3294(void) {}

s32 func_801f3298(u8 *evt);
s32 func_801f3298(u8 *evt) {
    *(void **)(*(u8 **)(evt + 0x168) + 0x69c) = (void *)func_801f3290;
    *(void **)(*(u8 **)(evt + 0x168) + 0x6a0) = (void *)func_801f3294;
    return 2;
}
