#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_801f6484(u8 *evt, s32 isFirstCall);

s32 func_801f6484(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 i;

    (void)isFirstCall;
    for (i = 1; i < 7; i++)
    {
        u8 *part = npcGetPartById(npc, i + 2);
        if (part != NULL)
        {
            *(u32 *)(part + 0x30) |= 0x80000000U;
            *(u32 *)(part + 0x2c) |= 0x10000006U;
            *(u32 *)(part + 0x98) |= 0x80U;
        }
    }
    return 2;
}

} // extern "C"
