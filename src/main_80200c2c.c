#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_80200c2c(u8 *evt);

s32 func_80200c2c(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 mode = evtGetValue(evt, args[0]);
    f32 start = evtGetFloat(evt, args[1]);
    f32 end = evtGetFloat(evt, args[2]);
    s32 max = evtGetValue(evt, args[3]);
    s32 cur = evtGetValue(evt, args[4]);
    s32 out = args[5];
    f32 val = intplGetValue(mode, cur, max, (f32)(s32)(100.0f * start), (f32)(s32)(100.0f * end));
    evtSetFloat(evt, out, 0.01f * val);
    return 2;
}

} // extern "C"
