#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f743c(u8 *evt, s32 isFirstCall);

s32 func_801f743c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetValue(evt, args[0], (s32)((*(u32 *)(npc + 0x46c) >> 5) & 1U));
    return 2;
}

} // extern "C"
