#include <common.h>

s32 func_8023479c(u8 *evt);
s32 func_8023479c(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(s32 *)(n + 0x514) = 1;
    *(f32 *)(n + 0x518) = *(f32 *)(n + 0x2a4);
    *(s32 *)(n + 0x51c) = 0;
    *(f32 *)(n + 0x45c) = 1000.0f;
    *(f32 *)(n + 0x44c) = 0.0f;
    return 2;
}
