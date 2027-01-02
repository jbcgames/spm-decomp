#include <common.h>

extern void func_801cc150(u8 *, u8 *, u8 *, s32, s32, s32);

void func_801fbcd8(u8 *p);
void func_801fbcd8(u8 *p) {
    *(s32 *)(*(u8 **)(p + 0x518) + 0x36d8) = 0;
    *(u32 *)(p + 8) &= ~0x800U;
}

void func_801fbcf4(u8 *a, u8 *b);
void func_801fbcf4(u8 *a, u8 *b) {
    *(s32 *)(*(u8 **)(a + 0x518) + 0x36d0) = 1;
    func_801cc150(a, b, b + 8, 0, *(s32 *)(b + 0x378), 0);
}
