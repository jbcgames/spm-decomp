#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80211dc8(u8 *evt, s32 isFirstCall);

s32 func_80211dc8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 limit;
    s32 res;

    (void)isFirstCall;
    switch (*(s32 *)(npc + 0x528))
    {
        case 0:
            limit = 1;
            break;
        case 1:
            limit = 2;
            break;
        case 2:
            limit = 3;
            break;
    }
    res = 0;
    if (*(s32 *)(npc + 0x534) < limit)
    {
        (*(s32 *)(npc + 0x534))++;
        res = 1;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
