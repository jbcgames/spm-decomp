#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801e4164(u8 *evt, s32 isFirstCall);

s32 func_801e4164(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));

    (void)isFirstCall;
    evtSetValue(evt, outVar, 0);
    if (*(s32 *)(npc + 0x314) != 5)
    {
        return 2;
    }
    if (*(s32 *)(npc + 0x408) != 0)
    {
        evtSetValue(evt, outVar, 1);
        return 2;
    }
    return 2;
}

} // extern "C"
