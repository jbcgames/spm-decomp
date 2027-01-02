#include <common.h>

extern u8 *lbl_805aea08;

s32 func_80213510(void *a, u16 *b, void **c, u16 **d);
s32 func_80213510(void *a, u16 *b, void **c, u16 **d) {
    *c = a;
    *d = b;
    return (*b != 1) ? 0 : 2;
}

s32 func_80213538(u8 *evt);
s32 func_80213538(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    u8 *p = lbl_805aea08 + *(s32 *)(n + 0x510) * 0x24;
    *(f32 *)(n + 0x2a0) = *(f32 *)(p + 8);
    *(f32 *)(n + 0x2a4) = *(f32 *)(p + 0xc);
    *(f32 *)(n + 0x2a8) = *(f32 *)(p + 0x10);
    return 2;
}
