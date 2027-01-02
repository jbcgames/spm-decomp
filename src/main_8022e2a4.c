#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_8022e2a4(u8 *evt, s32 isFirstCall);

s32 func_8022e2a4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *other;

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x514) == 0)
    {
        return 2;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x514));
    if (other == NULL)
    {
        *(s32 *)(npc + 0x514) = 0;
    }
    else if (*(s32 *)(other + 0x49c) != 0x67)
    {
        *(s32 *)(npc + 0x514) = 0;
    }
    return 2;
}

} // extern "C"
