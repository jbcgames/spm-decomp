#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *animPoseGetAnimBaseDataPtr(s32 id);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 reviseAngle(f32 angle);

s32 func_8022fa6c(u8 *evt, s32 isFirst);

s32 func_8022fa6c(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirst) {
        u8 *base = animPoseGetAnimBaseDataPtr(*(s32 *)(npc + 0x44));
        Vec minB = *(Vec *)(base + 0xd0);
        Vec maxB = *(Vec *)(base + 0xdc);
        Vec b1 = minB;
        Vec b2 = maxB;
        *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(evt + 0x7c) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(evt + 0x80) = (*(f32 *)(npc + 0xf4) * __fabsf(b2.y - b1.y)) * 0.5f;
        *(f32 *)(npc + 0xd8) = 0.0f;
        *(f32 *)(npc + 0xdc) = 37.0f;
    }
    f32 d = distABf(*(f32 *)(evt + 0x74), *(f32 *)(evt + 0x78), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4));
    *(f32 *)(npc + 0xbc) += 1.5f * (((d * 360.0f) / (*(f32 *)(evt + 0x80) * 6.2831854820251465f)) * (-1.0f * (f32)*(s32 *)(npc + 0x508)));
    *(f32 *)(npc + 0xbc) = reviseAngle(*(f32 *)(npc + 0xbc));
    *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(evt + 0x7c) = *(f32 *)(npc + 0x2a8);
    return 0;
}

} // extern "C"
