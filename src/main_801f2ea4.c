#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 irand(s32 max);

s32 func_801f2ea4(u8 *npc, u16 *part, u8 **outNpc, u16 **outPart);

s32 func_801f2ea4(u8 *npc, u16 *part, u8 **outNpc, u16 **outPart)
{
    u8 *p1;

    *outNpc = npc;
    *outPart = part;
    if (*(s32 *)(npc + 0x2f8) != 1)
    {
        return 2;
    }

    if (*(s32 *)(npc + 0x514) == 5 && (*part == 3 || *part == 4 || *part == 5))
    {
        return -1;
    }
    if (*(s32 *)(npc + 0x514) == 3 && *(s32 *)(npc + 0x49c) != 0x10e)
    {
        return -1;
    }

    p1 = npcGetPartById(npc, 1);
    if (*(s32 *)(p1 + 0x2b8) != 0 && *(s32 *)(p1 + 0x2bc) == 0)
    {
        if (irand(99) < *(s32 *)(p1 + 0x2c0))
        {
            *(s32 *)(p1 + 0x2bc) = 1;
            return -1;
        }
    }
    return 2;
}

} // extern "C"
