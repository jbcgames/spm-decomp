#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void PSVECScale(const Vec *src, Vec *dst, f32 scale);

s32 func_801d9074(u8 *evt);

s32 func_801d9074(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (*(s32 *)(npc + 0x40c) != 0 || *(s32 *)(npc + 0x408) != 0 || *(s32 *)(npc + 0x410) != 0) {
        return 2;
    }
    if (*(f32 *)(npc + 0x44c) >= *(f32 *)(npc + 0x45c)) {
        return 2;
    }
    *(f32 *)(npc + 0x3f0) = (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x518)) * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x514));
    *(f32 *)(npc + 0x3f8) = (-(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x518))) * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x514));
    *(f32 *)(npc + 0x3f4) = -(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x514));
    PSVECScale((Vec *)(npc + 0x3f0), (Vec *)(npc + 0x3f0), *(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444));
    return 0;
}

} // extern "C"
