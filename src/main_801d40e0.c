#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_801d40e0(u8 *evt, s32 isFirstCall);

s32 func_801d40e0(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    *(u32 *)(npcGetPartById(*(u8 **)(evt + 0x168), 9) + 0x98) |= 0x80U;
    return 2;
}

} // extern "C"
