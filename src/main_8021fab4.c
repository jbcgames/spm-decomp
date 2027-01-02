#include <common.h>

extern void func_801cc8d0(void);

void func_8021fab4(void);
void func_8021fab4(void) { func_801cc8d0(); }

void func_8021fab8(u8 *p);
void func_8021fab8(u8 *p) {
    *(s32 *)(p + 0x2f8) = 12;
    *(f32 *)(p + 0x518) *= -1.0f;
}

void func_8021fad4(void);
void func_8021fad4(void) {}

s32 func_8021fad8(u8 *evt);
s32 func_8021fad8(u8 *evt) {
    *(s32 *)(*(u8 **)(evt + 0x168) + 0x538) = -1;
    return 2;
}
