#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern f64 sqrt(f64 x);
extern f64 atan2(f64 y, f64 x);
extern f64 cos(f64 x);

s32 func_80223a10(u8 *evt, s32 isFirstCall);

s32 func_80223a10(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 a = evtGetFloat(evt, args[0]);
    f32 b = evtGetFloat(evt, args[1]);
    f32 c = evtGetFloat(evt, args[2]);
    f32 d = evtGetFloat(evt, args[3]);
    f32 r = (f32)sqrt(b * b + d * d);
    f32 ang = (f32)atan2(c, r);
    f32 val = (f32)cos(ang);
    (void)isFirstCall;
    evtSetValue(evt, args[4], (s32)(a * val));
    return 2;
}

} // extern "C"
