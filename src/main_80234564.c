#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80234564(u8 *evt);

s32 func_80234564(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 dist = (f32)evtGetValue(evt, args[0]);
    f32 ang = (f32)*(s32 *)(npc + 0x510);
    Vec pos;
    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4);
    pos.z = *(f32 *)(npc + 0x2a8);
    pos.x += dist * (f32)sin(0.01745329238474369f * ang);
    pos.z += dist * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, args[1], (s32)pos.x);
    evtSetValue(evt, args[2], (s32)pos.y);
    evtSetValue(evt, args[3], (s32)pos.z);
    return 2;
}

} // extern "C"
