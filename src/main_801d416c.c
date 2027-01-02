#include <common.h>

extern "C" {

extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern s32 irand(s32 max);
extern f32 reviseAngle(f32 a);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801d416c(u8 *evt);

s32 func_801d416c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    f32 pos[3];
    f32 home[3];
    pos[0] = *(f32 *)(npc + 0x2a0);
    pos[1] = *(f32 *)(npc + 0x2a4);
    pos[2] = *(f32 *)(npc + 0x2a8);
    home[0] = *(f32 *)(npc + 0x2e0);
    home[1] = *(f32 *)(npc + 0x2e4);
    home[2] = *(f32 *)(npc + 0x2e8);
    f32 ang = angleABf(pos[0], pos[2], home[0], home[2]);
    ang = reviseAngle(ang + (f32)(irand(0x28) - 0x14));
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang < 180.0f) {
            ang = 90.0f;
        } else {
            ang = 270.0f;
        }
    }
    f32 dist = 30.0f;
    if (*(s32 *)(npc + 0x51c) != 0) {
        *(s32 *)(npc + 0x51c) = 0;
        dist = (f32)(dist + 15.0);
    }
    f32 tx = dist * (f32)sin(0.01745329238474369f * ang) + *(f32 *)(npc + 0x2a0);
    f32 tz = dist * (-(f32)cos(0.01745329238474369f * ang)) + *(f32 *)(npc + 0x2a8);
    evtSetValue(evt, args[0], (s32)tx);
    evtSetValue(evt, args[1], (s32)tz);
    return 2;
}

} // extern "C"
