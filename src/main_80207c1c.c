#include <common.h>

extern s32 func_801b2640(u8 *p);

s32 func_80207c1c(u8 *p);
s32 func_80207c1c(u8 *p) {
    if (*(s32 *)(p + 0x40c) == 0) {
        return 0;
    }
    if (*(s32 *)(p + 0x524) >= 8 && *(s32 *)(p + 0x524) <= 12) {
        return 0;
    }
    return func_801b2640(p);
}

s32 func_80207c54(u8 *evt);
s32 func_80207c54(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(f32 *)(n + 0x51c) = 0.0f;
    *(f32 *)(n + 0x520) = 0.0f;
    return 2;
}
