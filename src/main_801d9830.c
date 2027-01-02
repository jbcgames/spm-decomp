#include <common.h>

extern "C" {

extern void animPoseWorldPositionEvalOn(s32 id);

s32 func_801d9830(u8 *evt, s32 isFirstCall);

s32 func_801d9830(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0x550) = 150.0f;
        *(f32 *)(npc + 0x55c) = 150.0f;
        *(f32 *)(npc + 0x554) = 75.0f;
        *(f32 *)(npc + 0x560) = 75.0f;
        *(f32 *)(npc + 0x558) = 20.0f;
        *(f32 *)(npc + 0x564) = 20.0f;
    } else {
        *(f32 *)(npc + 0x550) = 20.0f;
        *(f32 *)(npc + 0x55c) = 20.0f;
        *(f32 *)(npc + 0x554) = 75.0f;
        *(f32 *)(npc + 0x560) = 75.0f;
        *(f32 *)(npc + 0x558) = 150.0f;
        *(f32 *)(npc + 0x564) = 150.0f;
    }
    animPoseWorldPositionEvalOn(*(s32 *)(npc + 0x44));
    return 2;
}

} // extern "C"
