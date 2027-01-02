#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);

s32 func_801f66ec(u8 *evt, s32 isFirstCall);

s32 func_801f66ec(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0xb4) = reviseAngle(*(f32 *)(npc + 0xb4) + 60.0f * *(f32 *)(npc + 0x444));
    *(f32 *)(npc + 0xb8) = reviseAngle(*(f32 *)(npc + 0xb8) + 60.0f * *(f32 *)(npc + 0x444));
    *(f32 *)(npc + 0xbc) = reviseAngle(*(f32 *)(npc + 0xbc) + 60.0f * *(f32 *)(npc + 0x444));
    return 0;
}

} // extern "C"
