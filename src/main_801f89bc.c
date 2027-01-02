#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f89bc(u8 *evt, s32 isFirstCall);

s32 func_801f89bc(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    struct Vec3 mpos;
    struct Vec3 npos;
    f32 ang;
    (void)isFirstCall;
    npos.x = *(f32 *)(npc + 0x2a0);
    npos.y = *(f32 *)(npc + 0x2a4);
    npos.z = *(f32 *)(npc + 0x2a8);
    mpos.x = *(f32 *)(m + 0x5c);
    mpos.y = *(f32 *)(m + 0x60);
    mpos.z = *(f32 *)(m + 0x64);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mpos.z = npos.z;
    }
    ang = angleABf(npos.x, npos.z, mpos.x, mpos.z);
    evtSetValue(evt, args[0], (s32)ang);
    return 2;
}

} // extern "C"
