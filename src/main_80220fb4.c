#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80220fb4(u8 *evt);

s32 func_80220fb4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    marioGetPtr();
    f32 ang = (f32)*(s32 *)(npc + 0x53c);
    f32 x = *(f32 *)(npc + 0x2a0) + 50.0f * (f32)sin(0.01745329238474369f * ang);
    f32 y = *(f32 *)(npc + 0x2a4);
    f32 z = *(f32 *)(npc + 0x2a8) + 50.0f * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, args[0], (s32)x);
    evtSetValue(evt, args[1], (s32)y);
    evtSetValue(evt, args[2], (s32)z);
    return 2;
}

} // extern "C"
