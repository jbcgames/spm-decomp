#include <common.h>

extern "C" {

typedef struct Vec3_6420 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_6420;

typedef struct Mario80206420 {
    u8 pad_00[0x5c];
    Vec3_6420 pos; // 0x5c
} Mario80206420;

typedef struct Npc80206420 {
    u8 pad_00[0x2a0];
    Vec3_6420 pos; // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0x218];
    s32 dir;       // 0x508
} Npc80206420;

typedef struct Evt80206420 {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x150];
    Npc80206420 * npc; // 0x168
} Evt80206420;

typedef struct HitCheck80206420 {
    u8 pad_00[0xc];
    Vec3_6420 pos;  // 0x0c (r1+0x50)
    Vec3_6420 dir;  // 0x18 (r1+0x5c)
    u8 pad_24[0x18];
    f32 len;        // 0x3c (r1+0x80)
    u8 pad_40[0x4];
} HitCheck80206420;

extern void evtSetValue(Evt80206420 * evt, s32 expr, s32 val);
extern f32 func_801c38a4(Npc80206420 * npc);
extern Mario80206420 * marioGetPtr(void);
extern void PSVECNormalize(const Vec3_6420 * src, Vec3_6420 * dst);
extern s32 hitCheckVecFilter(HitCheck80206420 * chk, void * filter);

s32 func_80206420(Evt80206420 * evt);

s32 func_80206420(Evt80206420 * evt) {
    s32 dst = evt->pCurData[0];
    Npc80206420 * npc = evt->npc;
    evtSetValue(evt, dst, 1);

    Vec3_6420 p3, p2, p1;
    Vec3_6420 base;
    HitCheck80206420 chk;

    base.x = npc->pos.x;
    base.y = npc->pos.y;
    base.z = npc->pos.z;

    if (npc->is3D == 0) {
        f32 off = 1.0f + (0.5f * func_801c38a4(npc) + 9.0f);
        base.x += (f32)npc->dir * off;
        p1.x = base.x;
        p1.y = base.y;
        p1.z = base.z;
        p2.x = base.x;
        p2.y = base.y;
        p2.z = base.z;
        p3.x = base.x;
        p3.y = base.y;
        p3.z = base.z;
        p1.x -= 8.1f;
        p3.x += 8.1f;
    } else {
        base.z += 3.5f * (f32)npc->dir;
        if (marioGetPtr()->pos.x < base.x) {
            base.x -= 4.0f;
        } else {
            base.x += 4.0f;
        }
        p1.x = base.x;
        p1.y = base.y;
        p1.z = base.z;
        p2.x = base.x;
        p2.y = base.y;
        p2.z = base.z;
        p3.x = base.x;
        p3.y = base.y;
        p3.z = base.z;
        p1.z -= 8.1f;
        p3.z += 8.1f;
    }

    s32 hit = 0;
    Vec3_6420 down = { 0.0f, -1.0f, 0.0f };
    f32 h = 10.0f;
    chk.len = 15.0f + h;
    chk.dir = down;
    chk.pos.x = p2.x;
    chk.pos.z = p2.z;
    chk.pos.y = p2.y + h;
    PSVECNormalize(&chk.dir, &chk.dir);

    if (hitCheckVecFilter(&chk, NULL) != 0) {
        hit = 1;
    } else {
        chk.pos.x = p1.x;
        chk.pos.z = p1.z;
        if (hitCheckVecFilter(&chk, NULL) != 0) {
            hit = 1;
        } else {
            chk.pos.x = p3.x;
            chk.pos.z = p3.z;
            if (hitCheckVecFilter(&chk, NULL) != 0) {
                hit = 1;
            }
        }
    }

    if (hit == 0) {
        evtSetValue(evt, dst, 0);
    }

    return 2;
}

}
