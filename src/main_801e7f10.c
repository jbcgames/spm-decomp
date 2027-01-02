#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern u8 *npcIdToPtr(s32 id);

s32 func_801e7f10(u8 *evt, s32 isFirstCall);

s32 func_801e7f10(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *other;

    (void)isFirstCall;
    evtSetValue(evt, outVar, 1);

    if (*(s32 *)(npc + 0x530) == 0)
    {
        return 2;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x530));
    if (other == NULL)
    {
        return 2;
    }
    if (*(s32 *)(other + 0x2f8) != 1)
    {
        return 2;
    }
    if (*(s32 *)(other + 0x524) != *(s32 *)npc &&
        *(s32 *)(other + 0x528) != *(s32 *)npc &&
        *(s32 *)(other + 0x52c) != *(s32 *)npc)
    {
        return 2;
    }
    evtSetValue(evt, outVar, 0);
    return 2;
}

} // extern "C"
