#include <common.h>

s32 func_801d4600(u8 *evt, s32 isFirstCall);
s32 func_801d4600(u8 *evt, s32 isFirstCall) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32 *)(n + 0x460) = 3.0f;
        *(f32 *)(n + 0x450) = 0.0f;
    }
    *(u32 *)(n + 8) |= 0x800U;
    if (*(f32 *)(n + 0x460) <= *(f32 *)(n + 0x450) && *(s32 *)(n + 0x520) == 0) {
        *(u32 *)(n + 8) &= ~0x800U;
    }
    return 0;
}
