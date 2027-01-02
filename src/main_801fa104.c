#include <common.h>

extern void func_801cd3bc(u8 *n);

s32 func_801fa104(u8 *n);
s32 func_801fa104(u8 *n) {
    *(u32 *)(n + 8) |= 8U;
    return 1;
}

void func_801fa118(u8 *n);
void func_801fa118(u8 *n) {
    *(s32 *)(n + 0x2f8) = 12;
    if (*(f32 *)(n + 0x440) < 0.5f * *(f32 *)(n + 0x494)) {
        *(f32 *)(n + 0x3b4) += 180.0f;
        if (*(f32 *)(n + 0x3b4) >= 360.0f) {
            *(f32 *)(n + 0x3b4) -= 360.0f;
        }
    }
    func_801cd3bc(n);
}
