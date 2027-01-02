#include <common.h>

extern "C" {

typedef struct Vec3_BF38 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_BF38;

typedef struct Part8020BF38 {
    u8 pad_00[0x8];
    Vec3_BF38 pos; // 0x08
    u8 pad_14[0x364];
    s32 unk_378;   // 0x378
} Part8020BF38;

typedef struct Cam8020BF38 {
    u8 pad_00[0x158];
    s32 unk_158;   // 0x158
} Cam8020BF38;

typedef struct Npc8020BF38 {
    u8 pad_00[0xb4];
    f32 unk_b4;    // 0xb4
    f32 unk_b8;    // 0xb8
    f32 unk_bc;    // 0xbc
    u8 pad_c0[0x50];
    u8 unk_110;    // 0x110
    u8 pad_111[0x2df];
    Vec3_BF38 vel; // 0x3f0
    u8 pad_3fc[0xc];
    s32 hitWall;   // 0x408
    u8 pad_40c[0x38];
    f32 dt;        // 0x444
    u8 pad_448[0x54];
    s32 unk_49c;   // 0x49c
    u8 pad_4a0[0x68];
    s32 dir;       // 0x508
    u8 pad_50c[0x4];
    s32 unk_510;   // 0x510
} Npc8020BF38;

typedef struct Evt8020BF38 {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x5c];
    f32 speed;         // 0x74
    s32 maxSpeed;      // 0x78
    f32 progress;      // 0x7c
    Vec3_BF38 dir;     // 0x80
    u8 pad_8c[0xdc];
    Npc8020BF38 * npc; // 0x168
} Evt8020BF38;

extern const char lbl_80341428[];

extern s32 evtGetValue(Evt8020BF38 * evt, s32 val);
extern s32 marioCheck3d(void);
extern Npc8020BF38 * npcIdToPtr(s32 id);
extern Part8020BF38 * func_801c2480(Npc8020BF38 * npc, s32 is3D);
extern void func_801b4fcc(Part8020BF38 * part, Vec3_BF38 * outPos);
extern Part8020BF38 * npcGetPartById(Npc8020BF38 * npc, s32 id);
extern f32 func_80126e6c(void);
extern f32 compAngle(f32 a, f32 b);
extern void PSVECSubtract(const Vec3_BF38 * a, const Vec3_BF38 * b, Vec3_BF38 * ab);
extern void PSVECNormalize(const Vec3_BF38 * src, Vec3_BF38 * unit);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);
extern void func_801b0d10(s32 is3D, Npc8020BF38 * npc, Npc8020BF38 * target, Part8020BF38 ** outUnk, Part8020BF38 ** outPart);
extern void spsndSFXOn_3D(const char * name, Vec3_BF38 * pos);
extern void func_800987a4(s32 mode, f32 x, f32 y, f32 z, f32 scale);
extern void func_801c65e8(Npc8020BF38 * npc, Part8020BF38 * part, s32 a, s32 b, u32 c, s32 d);
extern void func_801aaca4(Npc8020BF38 * npc);
extern f32 PSVecMag(const Vec3_BF38 * v);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern Cam8020BF38 * camGetPtr(s32 id);

s32 func_8020bf38(Evt8020BF38 * evt, s32 isFirstCall);

s32 func_8020bf38(Evt8020BF38 * evt, s32 isFirstCall) {
    s32 mode = evtGetValue(evt, evt->pCurData[0]);
    Npc8020BF38 * npc = evt->npc;
    Npc8020BF38 * target;
    s32 is3D = 1;
    if (marioCheck3d() == 0) {
        is3D = 0;
    }
    target = npcIdToPtr(npc->unk_510);
    Vec3_BF38 npcPos;

    func_801b4fcc(func_801c2480(npc, is3D), &npcPos);

    if (isFirstCall != 0) {
        Vec3_BF38 targetPos;
        Vec3_BF38 diff;
        evt->speed = 0.0f;
        evt->progress = 0.2f;
        evt->maxSpeed = 450;

        Part8020BF38 * tpart = npcGetPartById(target, 1);
        if (mode <= 0) {
            targetPos.x = npcPos.x;
            targetPos.y = npcPos.y;
            targetPos.z = npcPos.z;
            if (compAngle(func_80126e6c(), 0.0f) < 90.0f) {
                targetPos.x -= 1000.0f;
            } else {
                targetPos.x += 1000.0f;
            }
            targetPos.y += 400.0f;
        } else {
            func_801b4fcc(tpart, &targetPos);
        }

        evt->dir.x = 0.0f;
        evt->dir.y = 0.0f;
        evt->dir.z = 0.0f;

        PSVECSubtract(&targetPos, &npcPos, &diff);
        PSVECNormalize(&diff, &diff);
        evt->dir = diff;
        if (evt->dir.x >= 0.0f) {
            npc->dir = 1;
        } else {
            npc->dir = -1;
        }
    }

    evt->progress += 1.3f * npc->dt;
    if (evt->progress < 1.0f) {
        evt->speed = intplGetValue(2, 0.0f, (f32)evt->maxSpeed, (s32)(1024.0f * evt->progress), 1024);
    } else {
        evt->speed = (f32)evt->maxSpeed;
    }

    s32 hit = 0;
    Part8020BF38 * outUnk;
    Part8020BF38 * hitPart = NULL;
    if (target != NULL) {
        func_801b0d10(is3D, npc, target, &outUnk, &hitPart);
        if (hitPart != NULL) {
            hit = 1;
            goto check_hit;
        }
    }
    if (npc->hitWall != 0) {
        hit = 1;
    }

check_hit:
    if (hit != 0) {
        if (hitPart != NULL) {
            spsndSFXOn_3D(lbl_80341428 + 0x81, &hitPart->pos);
        } else {
            spsndSFXOn_3D(lbl_80341428 + 0x81, &npcPos);
        }
        func_800987a4(2, npcPos.x, npcPos.y, npcPos.z, 1.0f);
        if (hitPart != NULL) {
            switch (target->unk_49c) {
                case 0x128:
                    func_801c65e8(npc, hitPart, 0x11, 4, 0x4000000, 0);
                    break;
                case 0x12c:
                    func_801c65e8(npc, hitPart, 0x11, 5, 0x4000000, 0);
                    break;
                default:
                    func_801c65e8(npc, hitPart, 0x11, outUnk->unk_378, 0x4000000, 0);
                    break;
            }
        }
        func_801aaca4(npc);
    }

    npc->vel.x += npc->dt * (evt->speed * evt->dir.x);
    npc->vel.y += npc->dt * (evt->speed * evt->dir.y);
    npc->vel.z += npc->dt * (evt->speed * evt->dir.z);

    if (mode == 2 && PSVecMag(&npc->vel) > 0.0f) {
        Vec3_BF38 v = npc->vel;
        PSVECNormalize(&v, &v);
        if (PSVecMag(&v) > 0.0f) {
            npc->unk_110 = 1;
            npc->unk_b4 = 0.0f;
            npc->unk_bc = angleABf(0.0f, 0.0f, v.x, v.y) - 90.0f;
            if (camGetPtr(5)->unk_158 == 1) {
                npc->unk_b8 = 0.0f;
            } else {
                npc->unk_b8 = angleABf(0.0f, 0.0f, v.z, v.y);
            }
        }
    }

    return 0;
}

}
