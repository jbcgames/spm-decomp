#include <common.h>

void func_8009f344(u8 *p, f32 x, f32 y, f32 z, u8 a, u8 b);
void func_8009f344(u8 *p, f32 x, f32 y, f32 z, u8 a, u8 b) { u8 *d = *(u8 **)(p + 0xc); *(f32 *)(d + 0x14) = x; *(f32 *)(d + 0x18) = y; *(f32 *)(d + 0x1c) = z; *(u8 *)(d + 0x30) = a; *(u8 *)(d + 0x31) = b; }

