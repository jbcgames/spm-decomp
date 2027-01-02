#include <common.h>

s32 func_801fee0c(u8 *a0, s32 a1);

s32 func_801fee0c(u8 *a0, s32 a1) {
    u8 *r5 = *(u8 **)(a0 + 0x168);
    u8 *r4 = *(u8 **)(r5 + 0x518);
    if (a1 != 0) {
        *(s32 *)(r4 + 0x36d0) = 0;
        *(f32 *)(r5 + 0x45c) = *(f32 *)(r4 + 0x36cc);
        *(f32 *)(r5 + 0x44c) = 0.0f;
    }
    if (*(s32 *)(r5 + 0x514) == 2) {
        *(f32 *)(r5 + 0x45c) = 0.0f;
        *(f32 *)(r5 + 0x44c) = 0.0f;
        return 2;
    }
    if (*(f32 *)(r5 + 0x45c) <= *(f32 *)(r5 + 0x44c)) {
        *(f32 *)(r4 + 0x36cc) = 3.0f;
        *(f32 *)(r5 + 0x45c) = 10.0f;
        *(f32 *)(r5 + 0x44c) = 0.0f;
        return 2;
    }
    return 0;
}
