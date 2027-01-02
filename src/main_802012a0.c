#include <common.h>

extern "C" {

typedef struct Vec3_12A0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_12A0;

typedef struct Mario802012A0 {
    u8 pad_00[0x5c];
    Vec3_12A0 pos;   // 0x5c
    u8 pad_68[0x130];
    f32 height;      // 0x198
} Mario802012A0;

typedef struct Npc802012A0 {
    u8 pad_00[0x2a0];
    Vec3_12A0 pos;   // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;        // 0x2ec
    u8 pad_2f0[0x218];
    s32 dir;         // 0x508
    u8 pad_50c[0x4];
    Vec3_12A0 aimDir; // 0x510
} Npc802012A0;

typedef struct Evt802012A0 {
    u8 pad_00[0x168];
    Npc802012A0 * npc; // 0x168
} Evt802012A0;

extern Mario802012A0 * marioGetPtr(void);
extern void PSVECSubtract(const Vec3_12A0 * a, const Vec3_12A0 * b, Vec3_12A0 * ab);
extern f32 PSVecSquareMag(const Vec3_12A0 * v);
extern void PSVECNormalize(const Vec3_12A0 * src, Vec3_12A0 * unit);
extern f32 PSVECDotProduct(const Vec3_12A0 * a, const Vec3_12A0 * b);
extern void PSVECScale(const Vec3_12A0 * src, Vec3_12A0 * dst, f32 scale);
extern void PSVECAdd(const Vec3_12A0 * a, const Vec3_12A0 * b, Vec3_12A0 * ab);
extern void evtSetFloat(Evt802012A0 * evt, s32 expr, f32 val);

s32 func_802012a0(Evt802012A0 * evt);

s32 func_802012a0(Evt802012A0 * evt) {
    Npc802012A0 * npc = evt->npc;
    Mario802012A0 * mario = marioGetPtr();

    Vec3_12A0 target;
    target.x = mario->pos.x;
    target.y = mario->pos.y;
    target.z = mario->pos.z;
    target.y += mario->height / 2.0f;

    Vec3_12A0 fwd;
    if (npc->is3D == 0) {
        target.z = npc->pos.z;
        fwd.x = (f32)npc->dir;
        fwd.y = 0.0f;
        fwd.z = 0.0f;
    } else {
        target.x = npc->pos.x;
        fwd.x = 0.0f;
        fwd.y = 0.0f;
        fwd.z = (f32)npc->dir;
    }

    Vec3_12A0 saved;
    saved.x = target.x;
    saved.y = target.y;
    saved.z = target.z;

    PSVECSubtract(&target, &npc->pos, &target);
    if (0.0f == PSVecSquareMag(&target)) {
        target.x = 1.0f;
    }
    PSVECNormalize(&target, &target);

    if (!(PSVECDotProduct(&target, &fwd) >= 0.5f)) {
        if (npc->is3D == 0) {
            saved.x = 0.5f * (f32)npc->dir;
            if (saved.y > npc->pos.y) {
                saved.y = 0.866f;
            } else {
                saved.y = -0.866f;
            }
            saved.z = 0.0f;
        } else {
            saved.x = 0.0f;
            if (saved.y > npc->pos.y) {
                saved.y = 0.866f;
            } else {
                saved.y = -0.866f;
            }
            saved.z = 0.5f * (f32)npc->dir;
        }
        PSVECScale(&saved, &saved, 100.0f);
        PSVECAdd(&npc->pos, &saved, &saved);
    }

    PSVECSubtract(&saved, &npc->pos, &target);
    if (0.0f == PSVecSquareMag(&target)) {
        target.x = 1.0f;
    }
    PSVECNormalize(&target, &target);

    npc->aimDir.x = target.x;
    npc->aimDir.y = target.y;
    npc->aimDir.z = target.z;

    evtSetFloat(evt, -30000000, saved.x);
    evtSetFloat(evt, -29999999, saved.y);
    evtSetFloat(evt, -29999998, saved.z);
    return 2;
}

}
