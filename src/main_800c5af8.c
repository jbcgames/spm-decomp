#include <common.h>

void func_800c5af8(u8 *p, f32 x, f32 y, f32 z);
void func_800c5af8(u8 *p, f32 x, f32 y, f32 z) { u8 *d = *(u8 **)(p + 0xc); *(f32 *)(d + 4) = x; *(f32 *)(d + 8) = y; *(f32 *)(d + 0xc) = z; }

