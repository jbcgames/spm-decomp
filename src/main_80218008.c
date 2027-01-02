#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80218008(u8 *evt, s32 isFirstCall);

s32 func_80218008(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    f32 mpos[3];
    f32 npos[3];
    f32 ang, dist;
    (void)isFirstCall;
    mpos[0] = *(f32 *)(m + 0x5c);
    mpos[1] = *(f32 *)(m + 0x60);
    mpos[2] = *(f32 *)(m + 0x64);
    npos[0] = *(f32 *)(npc + 0x2a0);
    npos[1] = *(f32 *)(npc + 0x2a4);
    npos[2] = *(f32 *)(npc + 0x2a8);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mpos[2] = npos[2];
    }
    ang = angleABf(npos[0], npos[2], mpos[0], mpos[2]);
    dist = distABf(npos[0], npos[2], mpos[0], mpos[2]);
    evtSetValue(evt, args[0], (s32)ang);
    evtSetValue(evt, args[1], (s32)dist);
    return 2;
}

} // extern "C"
