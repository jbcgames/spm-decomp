#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern s32 func_801f9050(u8 *npc, f32 a, f32 b);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f944c(u8 *evt, s32 isFirstCall);

s32 func_801f944c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 a = evtGetFloat(evt, args[0]);
    f32 b = evtGetFloat(evt, args[1]);
    s32 var = args[2];
    (void)isFirstCall;
    evtSetValue(evt, var, func_801f9050(npc, a, b));
    return 2;
}

} // extern "C"
