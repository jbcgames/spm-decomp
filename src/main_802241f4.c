#include <common.h>

s32 func_802241f4(u8 *evt);
s32 func_802241f4(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    u8 *q = *(u8 **)(n + 0x720);
    *(u8 **)(n + 0x720) = 0;
    if (q != 0) {
        *(s32 *)(q + 0x71c) = 0;
        *(f32 *)(q + 0xdc) = 0.0f;
        *(f32 *)(q + 0xbc) = 0.0f;
        *(u32 *)(q + 0x398) |= 1U;
    }
    return 2;
}
