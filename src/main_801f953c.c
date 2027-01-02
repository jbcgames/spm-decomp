#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern f32 frand(f32 max);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801f953c(u8 *evt);

s32 func_801f953c(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    marioGetPtr();
    f32 ang = (f32)*(s32 *)(npc + 0x510);
    Vec pos;
    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4);
    pos.z = *(f32 *)(npc + 0x2a8);
    s32 a0 = args[0];
    s32 a1 = args[1];
    s32 a2 = args[2];
    f32 r = 75.0f + frand(75.0f);
    pos.x += r * (f32)sin(0.01745329238474369f * ang);
    pos.z += r * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, a0, (s32)pos.x);
    evtSetValue(evt, a1, (s32)pos.y);
    evtSetValue(evt, a2, (s32)pos.z);
    return 2;
}

} // extern "C"
