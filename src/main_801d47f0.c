#include <common.h>

void func_801d47f0(void);
void func_801d47f0(void) {}

void func_801d47f4(void);
void func_801d47f4(void) {}

void func_801d47f8(void);
void func_801d47f8(void) {}

s32 func_801d47fc(u8 *evt);
s32 func_801d47fc(u8 *evt) {
    *(void **)(*(u8 **)(evt + 0x168) + 0x69c) = (void *)func_801d47f4;
    *(void **)(*(u8 **)(evt + 0x168) + 0x6a0) = (void *)func_801d47f8;
    return 2;
}
