#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f78fc(u8 *evt, s32 isFirstCall);

s32 func_801f78fc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetValue(evt, args[0], *(s32 *)(*(u8 **)(npc + 0x510) + 4));
    return 2;
}

} // extern "C"
