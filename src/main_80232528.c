#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern s32 irand(s32 max);

s32 func_80232528(u8 *evt);

s32 func_80232528(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a0 = args[0];
    f32 x = evtGetFloat(evt, a0);
    s32 a1 = args[1];
    f32 y = evtGetFloat(evt, a1);
    s32 a2 = args[2];
    f32 z = evtGetFloat(evt, a2);
    x += (f32)irand(20) - 10.0f;
    y = (f32)((s32)(y / 25.0f) * 25);
    z += (f32)(irand(40) - 20);
    evtSetFloat(evt, a0, x);
    evtSetFloat(evt, a1, y);
    evtSetFloat(evt, a2, z);
    return 2;
}

} // extern "C"
