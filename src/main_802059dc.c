#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802059dc(u8 *evt, s32 isFirstCall);

s32 func_802059dc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 var = (*(s32 **)(evt + 0x14))[0];
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x710) != 0) {
        evtSetValue(evt, var, 1);
    } else {
        evtSetValue(evt, var, 0);
    }
    return 2;
}

} // extern "C"
