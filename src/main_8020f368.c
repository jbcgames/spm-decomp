#include <common.h>

extern "C" {

typedef struct Vec3_F368 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_F368;

typedef struct Part8020F368 {
    u8 pad_00[0x8];
    Vec3_F368 pos; // 0x08
} Part8020F368;

typedef struct Npc8020F368 {
    u8 pad_00[0x3f0];
    Vec3_F368 vel; // 0x3f0
    u8 pad_3fc[0xc];
    s32 hitWall;   // 0x408
    u8 pad_40c[0x38];
    f32 dt;        // 0x444
    u8 pad_448[0xc0];
    s32 dir;       // 0x508
    u8 pad_50c[0x1c];
    s32 unk_528;   // 0x528
} Npc8020F368;

typedef struct Evt8020F368 {
    u8 pad_00[0x74];
    f32 speed;         // 0x74
    s32 maxSpeed;      // 0x78
    f32 progress;      // 0x7c
    Vec3_F368 dir;     // 0x80
    u8 pad_8c[0xdc];
    Npc8020F368 * npc; // 0x168
} Evt8020F368;

extern const char lbl_80341428[];

extern s32 marioCheck3d(void);
extern Npc8020F368 * npcIdToPtr(s32 id);
extern Part8020F368 * func_801c2480(Npc8020F368 * npc, s32 is3D);
extern void func_801b4fcc(Part8020F368 * part, Vec3_F368 * outPos);
extern Part8020F368 * npcGetPartById(Npc8020F368 * npc, s32 id);
extern void PSVECSubtract(const Vec3_F368 * a, const Vec3_F368 * b, Vec3_F368 * ab);
extern void PSVECNormalize(const Vec3_F368 * src, Vec3_F368 * unit);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);
extern void func_801b0d10(s32 is3D, Npc8020F368 * npc, Npc8020F368 * target, s32 * outUnk, Part8020F368 ** outPart);
extern void spsndSFXOn_3D(const char * name, Vec3_F368 * pos);
extern void func_800987a4(s32 mode, f32 x, f32 y, f32 z, f32 scale);
extern void func_801c65e8(Npc8020F368 * npc, Part8020F368 * part, s32 a, s32 b, u32 c, s32 d);
extern void func_801aaca4(Npc8020F368 * npc);

s32 func_8020f368(Evt8020F368 * evt, s32 isFirstCall);

s32 func_8020f368(Evt8020F368 * evt, s32 isFirstCall) {
    Npc8020F368 * npc = evt->npc;
    Npc8020F368 * target;
    s32 is3D = 1;
    if (marioCheck3d() == 0) {
        is3D = 0;
    }
    target = npcIdToPtr(npc->unk_528);
    Vec3_F368 npcPos;

    func_801b4fcc(func_801c2480(npc, is3D), &npcPos);

    if (isFirstCall != 0) {
        Vec3_F368 targetPos;
        Vec3_F368 diff;
        evt->speed = 0.0f;
        evt->progress = 0.2f;
        evt->maxSpeed = 450;

        func_801b4fcc(npcGetPartById(target, 1), &targetPos);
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
    s32 outUnk;
    Part8020F368 * hitPart = NULL;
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
            func_801c65e8(npc, hitPart, 0, 7, 0x4000000, 0);
        }
        func_801aaca4(npc);
    }

    npc->vel.x += npc->dt * (evt->speed * evt->dir.x);
    npc->vel.y += npc->dt * (evt->speed * evt->dir.y);
    npc->vel.z += npc->dt * (evt->speed * evt->dir.z);
    return 0;
}

}
