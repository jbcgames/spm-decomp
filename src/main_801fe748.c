#include <common.h>

extern "C" {

s32 func_801fe748(u8 *evt, s32 isFirstCall);

s32 func_801fe748(u8 *evt, s32 isFirstCall)
{
    u8 *p = *(u8 **)(*(u8 **)(evt + 0x168) + 0x518);
    (void)isFirstCall;
    *(f32 *)(p + 0x3530) = 1.0f;
    *(f32 *)(p + 0x3534) = (f32)*(s32 *)(p + 0x3540);
    *(s32 *)(p + 0x3538) = 0;
    *(s32 *)(p + 0x353c) = 8;
    return 2;
}

} // extern "C"
