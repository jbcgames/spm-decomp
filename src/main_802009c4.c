#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_801d0610(u8 *part);

s32 func_802009c4(u8 *evt, s32 isFirstCall);

s32 func_802009c4(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, *(s32 *)(npc + 0x2b8));

    (void)isFirstCall;
    evtSetValue(evt, outVar, 0);
    if (part != NULL && func_801d0610(part) != 0)
    {
        evtSetValue(evt, outVar, 1);
    }
    return 2;
}

} // extern "C"
