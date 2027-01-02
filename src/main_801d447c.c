#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801d447c(u8 *evt, s32 isFirstCall);

s32 func_801d447c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    struct Vec3 npos;
    struct Vec3 hpos;
    s32 *args;
    (void)isFirstCall;
    marioGetPtr();
    npos.x = *(f32 *)(npc + 0x2a0);
    npos.y = *(f32 *)(npc + 0x2a4);
    npos.z = *(f32 *)(npc + 0x2a8);
    hpos.x = *(f32 *)(npc + 0x2e0);
    hpos.y = *(f32 *)(npc + 0x2e4);
    hpos.z = *(f32 *)(npc + 0x2e8);
    args = *(s32 **)(evt + 0x14);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        npos.z = hpos.z;
    }
    if (distABf(npos.x, npos.z, hpos.x, hpos.z) > 25.0f) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

} // extern "C"
