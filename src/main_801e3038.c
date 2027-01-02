#include <common.h>

typedef f32 Mtx[3][4];

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad000[0x15c];
    f32 f15c;
    u8 pad160[0x4];
    f32 f164;
    f32 f168;
    u8 pad16c[0x4];
    f32 f170;
} Cam801e3038;

typedef struct Part801e3038 {
    u8 pad000[0x378];
    s32 i378;
    u8 pad37c[0x14];
    struct Part801e3038 *next;
} Part801e3038;

typedef struct {
    u8 pad000[0x14];
    Vec3 v14;
    u8 pad020[0x3c];
    Vec3 v5c;
    u8 pad068[0x238];
    Vec3 v2a0;
} Target801e3038;

typedef struct {
    u8 pad000[0xb4];
    Vec3 v0b4;
    u8 pad0c0[0x1e0];
    Vec3 pos;
    u8 pad2ac[0x60];
    s32 i30c;
    Target801e3038 *p310;
    s32 i314;
    void *p318;
    s32 i31c;
    u8 pad320[0x4];
    s32 i324;
    u8 pad328[0x8c];
    f32 f3b4;
    f32 speed;
    u8 pad3bc[0x30];
    f32 f3ec;
    u8 pad3f0[0x80];
    f32 f470;
    u8 pad474[0x28];
    s32 tribeId;
    u8 pad4a0[0x178];
    f32 f618;
    u8 pad61c[0xf8];
    Part801e3038 *p714;
} Npc801e3038;

typedef struct {
    u8 pad000[0x168];
    Npc801e3038 *ownerNPC;
} EvtEntry801e3038;

extern "C" {
Cam801e3038 *camGetPtr(s32 id);
s32 marioCalcDamageToEnemy(s32 a, s32 b);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
void PSVECSubtract(const Vec3 *a, const Vec3 *b, Vec3 *ab);
void PSMTXIdentity(Mtx m);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
f32 reviseAngle(f32 angle);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
s32 camCheck3d(s32 id);
void effSoftDelete(void *p);
void *func_800d0f58(s32 a, s32 b, f32 x, f32 y, f32 z, f32 s);

s32 func_801e3038(EvtEntry801e3038 *evt);
}

s32 func_801e3038(EvtEntry801e3038 *evt) {
    Npc801e3038 *npc = evt->ownerNPC;
    Mtx mtx0, mtxT, mtxR;
    Vec3 targetPos;
    Vec3 diff = {0.0f, 0.0f, 0.0f};
    Cam801e3038 *cam = camGetPtr(5);

    switch (npc->i30c) {
        case 0:
            targetPos = npc->p310->v5c;
            break;
        case 1:
            targetPos = npc->p310->v14;
            break;
        case 2:
            targetPos = npc->p310->v2a0;
            break;
    }

    npc->i324 = 0;

    switch (npc->i30c) {
        case 0:
        case 1: {
            Part801e3038 *p = npc->p714;
            while (p != NULL) {
                if (npc->tribeId == 0x14e) {
                    p->i378 = marioCalcDamageToEnemy(0xe, -1);
                } else if (npc->tribeId == 0x14f) {
                    p->i378 = marioCalcDamageToEnemy(0xd, -1);
                }
                p = p->next;
            }
            break;
        }
        case 2:
            break;
    }

    f32 camAngle = angleABf(cam->f15c, cam->f164, cam->f168, cam->f170);
    PSVECSubtract(&npc->pos, &targetPos, &diff);

    PSMTXIdentity(mtx0);
    PSMTXTrans(mtxT, diff.x, diff.y, diff.z);
    PSMTXRotRad(mtxR, 'z', 0.0174532924f * reviseAngle(-npc->f618));
    PSMTXConcat(mtxT, mtx0, mtx0);
    PSMTXConcat(mtxR, mtx0, mtx0);
    diff.x = mtx0[0][3];
    diff.z = mtx0[2][3];
    diff.y = 0.0f;

    PSMTXIdentity(mtx0);
    PSMTXTrans(mtxT, diff.x, diff.y, diff.z);
    PSMTXRotRad(mtxR, 'y', 0.0174532924f * reviseAngle(-camAngle));
    PSMTXConcat(mtxT, mtx0, mtx0);
    PSMTXConcat(mtxR, mtx0, mtx0);
    diff.x = mtx0[0][3];
    diff.y = mtx0[1][3];
    diff.z = mtx0[2][3];

    if (!camCheck3d(5)) {
        diff.z = 0.0f;
        if (diff.x == 0.0f) {
            diff.x = 1.0f;
        }
    } else {
        diff.x = 0.0f;
        if (diff.z == 0.0f) {
            diff.z = 1.0f;
        }
    }

    PSMTXIdentity(mtx0);
    PSMTXTrans(mtxT, diff.x, diff.y, diff.z);
    PSMTXRotRad(mtxR, 'y', 0.0174532924f * camAngle);
    PSMTXConcat(mtxT, mtx0, mtx0);
    PSMTXConcat(mtxR, mtx0, mtx0);
    diff.x = mtx0[0][3];
    diff.y = mtx0[1][3];
    diff.z = mtx0[2][3];

    npc->f3b4 = angleABf(0.0f, 0.0f, diff.x, diff.z);
    npc->f470 = 1.0f;

    switch (npc->i314) {
        case 5:
            npc->speed = 448.0f;
            if (npc->p318 != NULL) {
                effSoftDelete(npc->p318);
            }
            npc->p318 = func_800d0f58(0, 0, 0.0f, -1000.0f, 0.0f, 1.0f);
            break;
        case 2:
            npc->speed = 374.4f;
            npc->f470 = 0.9f;
            break;
        case 6:
            npc->speed = 288.0f;
            break;
        default:
            npc->speed = 288.0f;
            break;
    }

    npc->i31c = 0;
    npc->f3ec = 0.0f;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    npc->v0b4 = zero;
    return 2;
}
