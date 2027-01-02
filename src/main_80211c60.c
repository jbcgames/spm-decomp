#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_80211c60(u8 *evt, s32 isFirstCall);

s32 func_80211c60(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    f32 npos[3];
    f32 mpos[3];
    f32 ang;
    (void)isFirstCall;
    npos[0] = *(f32 *)(npc + 0x2a0);
    npos[1] = *(f32 *)(npc + 0x2a4);
    npos[2] = *(f32 *)(npc + 0x2a8);
    mpos[0] = *(f32 *)(m + 0x5c);
    mpos[1] = *(f32 *)(m + 0x60);
    mpos[2] = *(f32 *)(m + 0x64);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mpos[2] = npos[2];
    }
    ang = angleABf(npos[0], npos[2], mpos[0], mpos[2]);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang > 180.0f && ang < 360.0f) {
            *(s32 *)(npc + 0x508) = -1;
        } else {
            *(s32 *)(npc + 0x508) = 1;
        }
    } else {
        if (ang > 90.0f && ang < 270.0f) {
            *(s32 *)(npc + 0x508) = 1;
        } else {
            *(s32 *)(npc + 0x508) = -1;
        }
    }
    return 2;
}

} // extern "C"
