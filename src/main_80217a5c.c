#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80217a5c(u8 *evt);

s32 func_80217a5c(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 ang = (f32)irand(356);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang > 180.0f && ang < 360.0f) {
            ang = 270.0f;
        } else {
            ang = 90.0f;
        }
    }
    f32 r = 150.0f + (f32)irand(70);
    f32 x = r * (f32)sin(0.01745329238474369f * ang) + *(f32 *)(npc + 0x2a0);
    f32 z = r * (-(f32)cos(0.01745329238474369f * ang)) + *(f32 *)(npc + 0x2a8);
    evtSetValue(evt, args[0], (s32)x);
    evtSetValue(evt, args[1], (s32)z);
    return 2;
}

} // extern "C"
