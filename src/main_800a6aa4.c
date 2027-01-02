#include <common.h>

void func_800a6aa4(u8 *p, f32 x, f32 y, f32 z);
void func_800a6aa4(u8 *p, f32 x, f32 y, f32 z) {
    u8 *d = *(u8 **)(p + 0xc);
    *(f32 *)(d + 0xc) = x;
    *(f32 *)(d + 0x10) = y;
    *(f32 *)(d + 0x14) = z;
}

void func_800a6ab8(u8 *p, f32 x, f32 y, f32 z);
void func_800a6ab8(u8 *p, f32 x, f32 y, f32 z) {
    u8 *d = *(u8 **)(p + 0xc);
    *(f32 *)(d + 0x18) = x;
    *(f32 *)(d + 0x1c) = y;
    *(f32 *)(d + 0x20) = z;
    if (*(s32 *)d == 1) {
        *(f32 *)(d + 0x1c) += 2.0f;
    } else if (*(u8 *)(d + 0x2ca) == 0) {
        *(f32 *)(d + 0x1c) += 2.0f;
    }
}
