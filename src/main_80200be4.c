#include <common.h>

extern void func_801c2558(u8 *p, s32 a1);

void func_80200be4(u8 *p, s32 a1);
void func_80200be4(u8 *p, s32 a1) {
    u8 *q = *(u8 **)(p + 0x38c);
    f32 v = (*(f32 *)(q + 0xf4) - 1.0f) * *(f32 *)(q + 0x3c);
    *(f32 *)(q + 0x20) = 0.5f * v;
    *(f32 *)(q + 0xa0) = 0.3f * -(*(f32 *)(q + 0xf4) * *(f32 *)(q + 0x3c));
    *(f32 *)(p + 0x20) = v;
    func_801c2558(p, a1);
}
