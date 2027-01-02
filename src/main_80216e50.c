#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct HitCheck {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Vec pos;
    Vec dir;
    Vec hitPos;
    Vec hitNorm;
    f32 dist;
    void *userData;
} HitCheck;

extern s32 func_801bcc8c(void *);
extern s32 hitCheckVecFilter(HitCheck *, s32 (*)(void *));
extern double fabs(double);

s32 func_80216e50(u8 *npc, HitCheck *out, Vec *pos);

s32 func_80216e50(u8 *npc, HitCheck *out, Vec *pos) {
    Vec base;
    if (pos != 0) {
        base = *pos;
    } else {
        base.x = *(f32 *)(npc + 0x2a0);
        base.y = *(f32 *)(npc + 0x2a4);
        base.z = *(f32 *)(npc + 0x2a8);
    }

    f32 maxDist = 6.0f;
    HitCheck hc;
    hc.dist = maxDist;
    hc.userData = npc;
    s32 found = 0;
    f32 face = (f32)*(s32 *)(npc + 0x508);

    Vec dir1 = {0.0f, 1.0f, 0.0f};
    hc.pos.x = base.x;
    hc.pos.y = base.y - 1.0f;
    hc.pos.z = base.z;
    hc.dir = dir1;

    s32 hit = hitCheckVecFilter(&hc, func_801bcc8c);
    if (hit != 0 && maxDist > (f32)fabs(hc.dist)) {
        found = 1;
        *out = hc;
    }

    if (pos != 0) {
        return hit != 0;
    }

    hc.pos = base;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        hc.pos.x += (*(f32 *)(npc + 0x3a0) * 0.5f) * face;
    } else {
        hc.pos.z += (*(f32 *)(npc + 0x3a0) * 0.5f) * face;
    }

    Vec dir2 = {0.0f, 1.0f, 0.0f};
    hc.pos.y -= 1.0f;
    hc.dir = dir2;

    if (hitCheckVecFilter(&hc, func_801bcc8c) != 0 && maxDist > (f32)fabs(hc.dist)) {
        found = 1;
        *out = hc;
    }

    return found != 0;
}

}
