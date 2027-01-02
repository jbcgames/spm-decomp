#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_8020fc1c(u8 *evt, s32 isFirstCall);

s32 func_8020fc1c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 var = (*(s32 **)(evt + 0x14))[0];
    f32 x, y, z;
    (void)isFirstCall;
    evtSetValue(evt, var, 0);
    x = *(f32 *)(npc + 0x2a0);
    y = *(f32 *)(npc + 0x2a4);
    z = *(f32 *)(npc + 0x2a8);
    if (x < -230.0f || x > 230.0f || y < 0.0f || y > 300.0f || z < -130.0f || z > 130.0f) {
        evtSetValue(evt, var, 1);
        return 2;
    }
    if (*(s32 *)(npc + 0x518) == 3 && y < -50.0f) {
        evtSetValue(evt, var, 1);
        return 2;
    }
    return 2;
}

} // extern "C"
