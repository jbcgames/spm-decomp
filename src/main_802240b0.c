#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802240b0(u8 *evt, s32 isFirstCall);

s32 func_802240b0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *p = *(u8 **)(npc + 0x720);
    s32 val = 0;
    (void)isFirstCall;
    if (p != NULL) {
        val = (s32)(p + 0x24);
    }
    evtSetValue(evt, (*(s32 **)(evt + 0x14))[0], val);
    return 2;
}

} // extern "C"
