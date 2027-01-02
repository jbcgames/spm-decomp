#include <common.h>

extern "C" {

extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_80227d8c(u8 *evt, s32 isFirstCall);

s32 func_80227d8c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    evtSetFloat(evt, args[0], *(f32 *)(npc + 0x2a0));
    evtSetFloat(evt, args[1], *(f32 *)(*(u8 **)(npc + 0x64c) + 0xf4));
    evtSetFloat(evt, args[2], *(f32 *)(npc + 0x2a8));
    return 2;
}

} // extern "C"
