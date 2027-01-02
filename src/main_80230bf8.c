#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80230bf8(u8 *evt, s32 isFirstCall);

s32 func_80230bf8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    evtSetValue(evt, args[0], *(s32 *)(npc + 0x2fc));
    return 2;
}

} // extern "C"
