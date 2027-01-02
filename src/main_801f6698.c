#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_801f6698(u8 *evt, s32 isFirstCall);

s32 func_801f6698(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(u32 *)(npcGetPartById(npc, 1) + 0x30) |= 0x80000004U;
    *(u32 *)(npc + 0x3e4) |= 1U;
    return 2;
}

} // extern "C"
