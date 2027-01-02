#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80218100(u8 *evt);

s32 func_80218100(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    f32 ang = (f32)evtGetValue(evt, args[0]);
    f32 r = (f32)evtGetValue(evt, args[1]);
    f32 x = r * (f32)sin(0.01745329238474369f * ang);
    f32 z = r * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, args[2], (s32)x);
    evtSetValue(evt, args[3], (s32)z);
    return 2;
}

} // extern "C"
