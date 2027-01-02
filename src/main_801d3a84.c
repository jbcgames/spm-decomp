#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *npcIdToPtr(s32 id);

s32 func_801d3a84(u8 *evt, s32 isFirstCall);

s32 func_801d3a84(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 val;
    u8 *p;

    (void)isFirstCall;
    val = evtGetValue(evt, args[0]);
    p = npcIdToPtr(*(s32 *)(npc + 0x51c));
    if (p != NULL)
    {
        *(s32 *)(p + 0x514) = val;
    }
    p = npcIdToPtr(*(s32 *)(npc + 0x520));
    if (p != NULL)
    {
        *(s32 *)(p + 0x514) = val;
    }
    p = npcIdToPtr(*(s32 *)(npc + 0x524));
    if (p != NULL)
    {
        *(s32 *)(p + 0x514) = val;
    }
    return 2;
}

} // extern "C"
