#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_8024b128(u8 *evt, s32 isFirstCall);

s32 func_8024b128(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 ang = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(m + 0x5c), *(f32 *)(m + 0x60) + 0.5f * *(f32 *)(m + 0x198));
    (void)isFirstCall;
    evtSetValue(evt, (*(s32 **)(evt + 0x14))[0], (s32)ang);
    return 2;
}

} // extern "C"
