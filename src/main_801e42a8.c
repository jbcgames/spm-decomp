#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801e42a8(u8 *evt, s32 isFirstCall);

s32 func_801e42a8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 var = args[0];

    (void)isFirstCall;
    evtSetValue(evt, var, 1);
    if ((*(u32 *)(npc + 0x654) & 2U) == 0)
    {
        evtSetValue(evt, var, 0);
    }
    else
    {
        evtSetValue(evt, var, 1);
    }
    return 2;
}

} // extern "C"
