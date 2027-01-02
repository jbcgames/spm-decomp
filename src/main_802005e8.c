#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802005e8(u8 *evt, s32 isFirstCall);

s32 func_802005e8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 res = 0;
    (void)isFirstCall;
    if (*(f32 *)(npc + 0x2bc) != *(f32 *)(npc + 0x2a0) ||
        *(f32 *)(npc + 0x2c0) != *(f32 *)(npc + 0x2a4) ||
        *(f32 *)(npc + 0x2c4) != *(f32 *)(npc + 0x2a8) ||
        *(s32 *)(npc + 0x10c) == 2) {
        res = 1;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
