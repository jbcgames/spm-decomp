#include <common.h>

void func_800d10d0(u8 *p, f32 *x, f32 *y, f32 *z);
void func_800d10d0(u8 *p, f32 *x, f32 *y, f32 *z) {
    u8 *d = *(u8 **)(p + 0xc);
    *x = *(f32 *)(d + 4);
    *y = *(f32 *)(d + 8);
    *z = *(f32 *)(d + 0xc);
}

void func_800d10f0(u8 *p, f32 v);
void func_800d10f0(u8 *p, f32 v) {
    *(f32 *)(*(u8 **)(p + 0xc) + 0x10) = v;
}
