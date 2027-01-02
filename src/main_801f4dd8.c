#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 partId);

s32 func_801f4dd8(u8 *npc, u8 *part, u8 **outNpc, u8 **outPart);

s32 func_801f4dd8(u8 *npc, u8 *part, u8 **outNpc, u8 **outPart)
{
    u8 *p2;

    *outNpc = npc;
    *outPart = part;
    p2 = npcGetPartById(npc, 2);
    if (*(s32 *)(npc + 0x2f8) != 1)
    {
        return 2;
    }
    if (p2 != NULL && *(s32 *)(p2 + 0x2bc) != 0 && *(u16 *)part == 2)
    {
        *(s32 *)(part + 0x2a8) = 1;
        (*(s32 *)(part + 0x2b4))++;
        return -1;
    }
    return 2;
}

} // extern "C"
