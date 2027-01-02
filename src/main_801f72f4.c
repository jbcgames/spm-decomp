#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_801f72f4(u8 *evt);

s32 func_801f72f4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 a0 = args[0];
    s32 a1 = args[1];
    f32 ang = evtGetFloat(evt, args[2]);
    f32 spd = evtGetFloat(evt, args[3]);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        f32 x = evtGetFloat(evt, a0);
        if (ang < 180.0f) {
            x += spd;
        } else {
            x += -spd;
        }
        evtSetFloat(evt, a0, x);
    } else {
        f32 x = evtGetFloat(evt, a0);
        f32 z = evtGetFloat(evt, a1);
        f32 rad = 0.01745329238474369f * ang;
        f32 nx = x + spd * (f32)sin(rad);
        f32 nz = z - spd * (f32)cos(rad);
        evtSetFloat(evt, a0, nx);
        evtSetFloat(evt, a1, nz);
    }
    return 2;
}

} // extern "C"
