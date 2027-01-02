#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 var);

s32 func_8020454c(u8 *evt, s32 isFirstCall);

s32 func_8020454c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0x3b8) = evtGetFloat(evt, args[0]);
    return 2;
}

} // extern "C"
