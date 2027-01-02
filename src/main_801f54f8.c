#include <common.h>

s32 func_801f54f8(u8 *a0, u8 *a1);
s32 func_801f557c(u8 *a0);

s32 func_801f54f8(u8 *a0, u8 *a1) {
    f32 x = *(f32 *)(a1 + 0x2a0);
    f32 y, z;
    if (x < *(f32 *)(a0 + 0x6dc)) {
        return 1;
    }
    if (x > *(f32 *)(a0 + 0x6e0)) {
        return 1;
    }
    y = *(f32 *)(a1 + 0x2a4);
    if (y > *(f32 *)(a0 + 0x6e4)) {
        return 1;
    }
    if (y < *(f32 *)(a0 + 0x6e8)) {
        return 1;
    }
    z = *(f32 *)(a1 + 0x2a8);
    if (z < *(f32 *)(a0 + 0x6ec)) {
        return 1;
    }
    return z > *(f32 *)(a0 + 0x6f0);
}

s32 func_801f557c(u8 *a0) {
    u8 *r4 = *(u8 **)(*(u8 **)(a0 + 0x168) + 0x510);
    *(s32 *)(r4 + 0x75c) = 1;
    return 2;
}
