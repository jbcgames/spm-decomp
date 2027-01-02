#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);

s32 func_801e39b0(u8 *evt, s32 isFirstCall);

s32 func_801e39b0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0xb8) = reviseAngle(*(f32 *)(npc + 0xb8) + 6.0f * (360.0f * *(f32 *)(npc + 0x444)));
    *(f32 *)(npc + 0xbc) = reviseAngle(*(f32 *)(npc + 0xbc) - 0.42f * (360.0f * *(f32 *)(npc + 0x444)));
    return 2;
}

} // extern "C"
