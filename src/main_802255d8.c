#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 id);
extern s32 camCheck3d(s32 id);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 reviseAngle(f32 angle);
extern f32 compAngle(f32 a, f32 b);

f32 func_802255d8(u8 *npc);

f32 func_802255d8(u8 *npc) {
    s32 dir = *(s32 *)(npc + 0x508);
    u8 *cam = camGetPtr(5);
    u32 flags = *(u32 *)(npc + 0x88);
    f32 ang;
    if ((flags & 0x01000000) == 0) {
        if (flags & 0x20) {
            ang = *(f32 *)(npc + 0x104);
        } else if (dir > 0) {
            ang = 180.0f;
        } else {
            ang = 0.0f;
        }
    } else {
        ang = 0.0f;
    }
    ang = ((((ang + *(f32 *)(npc + 0x4e8)) + *(f32 *)(npc + 0x3c4)) - *(f32 *)(npc + 0x3c8)) + *(f32 *)(npc + 0x3e8)) + *(f32 *)(npc + 0xb8);
    if (flags & 0x100) {
        if (camCheck3d(5) != 0) {
            ang += -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
        } else {
            ang += -*(f32 *)(camGetPtr(5) + 0x180);
        }
    }
    ang += angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
    return compAngle(0.0f, reviseAngle(ang));
}

} // extern "C"
