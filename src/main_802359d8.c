#include <common.h>

s32 func_802359d8(u8 *evt);
s32 func_802359d8(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(s32 *)(n + 0x568) = 0;
    *(s32 *)(n + 0x42c) = 0;
    *(s32 *)(n + 0x428) = 0;
    *(s32 *)(n + 0x41c) = 0;
    *(s32 *)(n + 0x418) = 0;
    *(f32 *)(n + 0x494) = 0.0f;
    *(f32 *)(n + 0x3b8) = 54.0f;
    return 2;
}
