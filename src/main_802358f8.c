#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_802358f8(u8 *evt, s32 isFirstCall);

s32 func_802358f8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);

    (void)isFirstCall;
    if (part == NULL)
    {
        return 0;
    }

    if (*(s32 *)(npc + 0x514) >= *(s32 *)(npc + 0x510))
    {
        *(s32 *)(npc + 0x510) += 3;
        if (*(s32 *)(npc + 0x514) < *(s32 *)(npc + 0x510))
        {
            *(s32 *)(npc + 0x510) = *(s32 *)(npc + 0x514);
        }
    }
    else
    {
        *(s32 *)(npc + 0x510) -= 6;
        if (*(s32 *)(npc + 0x514) >= *(s32 *)(npc + 0x510))
        {
            *(s32 *)(npc + 0x510) = *(s32 *)(npc + 0x514);
        }
    }

    if (*(s32 *)(npc + 0x510) == 0xff)
    {
        *(u32 *)(part + 0x30) &= ~0x80000800U;
        *(u32 *)(part + 0x2c) &= ~6U;
    }
    else
    {
        *(u32 *)(part + 0x30) |= 0x80000800U;
        *(u32 *)(part + 0x2c) |= 6U;
    }

    *(u8 *)(npc + 0xff) = (u8)*(s32 *)(npc + 0x510);
    return 0;
}

} // extern "C"
