#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);

s32 func_80202e6c(u8 *evt, s32 isFirstCall);

s32 func_80202e6c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(s32 *)(npc + 0x2fc) = evtGetValue(evt, args[0]);
    return 2;
}

} // extern "C"
