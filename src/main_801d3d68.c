#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 irand(s32 max);
extern f32 reviseAngle(f32 angle);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801d3d68(u8 *evt);

s32 func_801d3d68(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    Vec p1, p2;
    p1.x = *(f32 *)(npc + 0x2a0);
    p1.y = *(f32 *)(npc + 0x2a4);
    p1.z = *(f32 *)(npc + 0x2a8);
    p2.x = *(f32 *)(npc + 0x2e0);
    p2.y = *(f32 *)(npc + 0x2e4);
    p2.z = *(f32 *)(npc + 0x2e8);
    f32 ang = angleABf(p1.x, p1.z, p2.x, p2.z);
    ang = reviseAngle(ang + (f32)(irand(40) - 20));
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang < 180.0f) {
            ang = 90.0f;
        } else {
            ang = 270.0f;
        }
    }
    f32 nx = *(f32 *)(npc + 0x2a0) + 30.0f * (f32)sin(0.01745329238474369f * ang);
    f32 nz = *(f32 *)(npc + 0x2a8) + 30.0f * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, args[0], (s32)nx);
    evtSetValue(evt, args[1], (s32)nz);
    return 2;
}

} // extern "C"
