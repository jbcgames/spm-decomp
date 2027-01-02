#include <common.h>

s32 func_801d95b8(u8 *evt);
s32 func_801d95b8(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(f32 *)(n + 0x538) = *(f32 *)(n + 0x2a0);
    *(f32 *)(n + 0x53c) = *(f32 *)(n + 0x2a4);
    *(f32 *)(n + 0x540) = *(f32 *)(n + 0x2a8);
    return 2;
}
