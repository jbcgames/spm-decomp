#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 PSVECDistance(u8 *a, u8 *b);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801d3cc0(u8 *evt, s32 isFirstCall);

s32 func_801d3cc0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args;
    f32 d;
    (void)isFirstCall;
    marioGetPtr();
    args = *(s32 **)(evt + 0x14);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        d = distABf(*(f32 *)(npc + 0x2e0), *(f32 *)(npc + 0x2e4), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4));
    } else {
        d = PSVECDistance(npc + 0x2a0, npc + 0x2e0);
    }
    if (d < 50.0f) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

} // extern "C"
