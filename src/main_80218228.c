#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80218228(u8 *evt, s32 isFirstCall);

s32 func_80218228(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 cur = *(s32 *)(npc + 0x518);
    s32 res;

    (void)isFirstCall;
    if (cur == 0)
    {
        res = 1;
    }
    else
    {
        res = (*(s32 *)(npc + 0x51c) != cur);
    }
    *(s32 *)(npc + 0x51c) = cur;
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
