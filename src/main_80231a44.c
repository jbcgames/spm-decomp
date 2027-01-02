#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_80231a44(u8 *evt, s32 isFirstCall);

s32 func_80231a44(u8 *evt, s32 isFirstCall)
{
    u8 *part;
    (void)isFirstCall;
    part = npcGetPartById(*(u8 **)(evt + 0x168), 5);
    *(f32 *)(part + 0xd8) = 0.0f;
    return 2;
}

} // extern "C"
