#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802346b0(u8 *evt, s32 isFirstCall);

s32 func_802346b0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    f32 dy = 0.5f * __fabsf(*(f32 *)(npc + 0x2a4) - *(f32 *)(npc + 0x518));
    f32 t = 0.7f * (f32)(*(s32 *)(npc + 0x51c));
    s32 flag = 0;
    (void)isFirstCall;
    if (dy < 3.0f) {
        flag = 1;
    }
    evtSetValue(evt, args[0], (s32)dy);
    evtSetValue(evt, args[1], (s32)t);
    evtSetValue(evt, args[2], flag);
    return 2;
}

} // extern "C"
