#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801d5950(u8 *evt);

s32 func_801d5950(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 v0 = args[0];
    s32 v1 = args[1];
    s32 v2 = args[2];
    f32 phi = (f32)irand(0x167);
    f32 theta = (f32)irand(0x167);
    f32 r = (f32)(irand(0x28) + 0x14);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        phi = 90.0f;
    }
    f32 st = (f32)sin(0.01745329238474369f * theta);
    f32 x = (r * (f32)sin(0.01745329238474369f * phi)) * st;
    f32 ct = (f32)cos(0.01745329238474369f * theta);
    f32 y = (r * (f32)sin(0.01745329238474369f * phi)) * (-ct);
    f32 z = r * (f32)cos(0.01745329238474369f * phi);
    x += *(f32 *)(npc + 0x2a0);
    y += *(f32 *)(npc + 0x2a4);
    z += *(f32 *)(npc + 0x2a8);
    evtSetValue(evt, v0, (s32)x);
    evtSetValue(evt, v1, (s32)y);
    evtSetValue(evt, v2, (s32)z);
    return 2;
}

} // extern "C"
