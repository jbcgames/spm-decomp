#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);

s32 func_8021e840(u8 *evt, s32 isFirstCall);

s32 func_8021e840(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(s32 *)(npc + 0x538) = (s32)reviseAngle(180.0f + (f32)*(s32 *)(npc + 0x538));
    return 2;
}

} // extern "C"
