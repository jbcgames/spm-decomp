#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 evtGetValue(u8 *evt, s32 arg);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80227b18(u8 *evt);

s32 func_80227b18(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    marioGetPtr();
    f32 x, z, ang, r;
    ang = (f32)evtGetValue(evt, args[0]);
    r = (f32)evtGetValue(evt, args[1]);
    x = r * (f32)sin(0.01745329238474369f * ang);
    z = r * (-(f32)cos(0.01745329238474369f * ang));
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang > 180.0f && ang < 360.0f) {
            *(s32 *)(npc + 0x508) = -1;
        } else {
            *(s32 *)(npc + 0x508) = 1;
        }
    } else {
        if (ang > 90.0f && ang < 270.0f) {
            *(s32 *)(npc + 0x508) = 1;
        } else {
            *(s32 *)(npc + 0x508) = -1;
        }
    }
    evtSetValue(evt, args[2], (s32)x);
    evtSetValue(evt, args[3], (s32)z);
    return 2;
}

} // extern "C"
