#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);

s32 func_801f6c58(u8 *evt);

s32 func_801f6c58(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    s32 is3d = *(s32 *)(npc + 0x2ec);
    f32 dist;
    if (is3d != marioCheck3d()) {
        dist = 8192.0f;
    } else if (is3d == 0) {
        f32 dx = *(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c);
        if (dx * (f32)*(s32 *)(npc + 0x508) < 0.0f) {
            dist = __fabsf(dx);
        } else {
            dist = 8192.0f;
        }
    } else {
        f32 ang = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64));
        s32 dir = *(s32 *)(npc + 0x508);
        if ((dir < 0 && ang >= 180.0f) || (dir > 0 && ang < 180.0f)) {
            dist = distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64));
        } else {
            dist = 8192.0f;
        }
    }
    evtSetFloat(evt, args[0], dist);
    return 2;
}

} // extern "C"
