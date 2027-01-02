#include <common.h>

extern void func_800631b8(void *);

void func_8009a6b0(u8 *p, f32 x, f32 y, f32 z);
void func_8009a6b0(u8 *p, f32 x, f32 y, f32 z) {
    u8 *d = *(u8 **)(p + 0xc);
    *(f32 *)(d + 4) = x;
    *(f32 *)(d + 8) = y;
    *(f32 *)(d + 0xc) = z;
}

void func_8009a6c4(u8 *p, f32 *x, f32 *y, f32 *z);
void func_8009a6c4(u8 *p, f32 *x, f32 *y, f32 *z) {
    u8 *d = *(u8 **)(p + 0xc);
    *x = *(f32 *)(d + 4);
    *y = *(f32 *)(d + 8);
    *z = *(f32 *)(d + 0xc);
}

void func_8009a6e4(u8 *p);
void func_8009a6e4(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0xf8); }

void func_8009a6f0(u8 *p, s32 v);
void func_8009a6f0(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x30) = v + 1; }
