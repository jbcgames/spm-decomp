#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 irand(s32 max);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern void func_801ef5a8(Vec *out);

s32 func_801f3758(u8 *evt);

s32 func_801f3758(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a0 = args[0];
    s32 a1 = args[1];
    s32 a2 = args[2];
    Vec v = { 0.0f, 0.0f, 0.0f };
    switch (irand(20)) {
        case 0:
            evtSetFloat(evt, a0, 200.0f);
            evtSetFloat(evt, a1, 0.0f);
            evtSetFloat(evt, a2, 0.0f);
            return 2;
        case 1:
            evtSetFloat(evt, a0, -200.0f);
            evtSetFloat(evt, a1, 0.0f);
            evtSetFloat(evt, a2, 0.0f);
            return 2;
        case 2:
            evtSetFloat(evt, a0, 70.0f);
            evtSetFloat(evt, a1, 0.0f);
            evtSetFloat(evt, a2, 0.0f);
            return 2;
        default:
            func_801ef5a8(&v);
            evtSetFloat(evt, a0, v.x);
            evtSetFloat(evt, a1, v.y);
            evtSetFloat(evt, a2, v.z);
            return 2;
    }
}

} // extern "C"
