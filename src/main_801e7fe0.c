#include <common.h>

extern "C" {

typedef f32 Mtx34[3][4];

typedef struct Vec3_801E7FE0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_801E7FE0;

typedef struct Mario801E7FE0 {
    u8 pad_00[0x5c];
    Vec3_801E7FE0 pos; // 0x5c
} Mario801E7FE0;

typedef struct Npc801E7FE0 {
    u8 pad_00[0x2a0];
    Vec3_801E7FE0 pos; // 0x2a0
    u8 pad_2ac[0x2ec - 0x2ac];
    s32 is3D;          // 0x2ec
    u8 pad_2f0[0x3f0 - 0x2f0];
    Vec3_801E7FE0 vel; // 0x3f0
    u8 pad_3fc[0x408 - 0x3fc];
    s32 hitWall;       // 0x408
    s32 hitFloor;      // 0x40c
    s32 hitCeil;       // 0x410
    u8 pad_414[0x444 - 0x414];
    f32 dt;            // 0x444
    u8 pad_448[0x514 - 0x448];
    s32 mode;          // 0x514
    Vec3_801E7FE0 dir; // 0x518
    f32 speed;         // 0x524
    f32 timer;         // 0x528
} Npc801E7FE0;

typedef struct Evt801E7FE0 {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x168 - 0x18];
    Npc801E7FE0 * npc; // 0x168
} Evt801E7FE0;

extern s32 evtGetValue(Evt801E7FE0 * evt, s32 val);
extern Mario801E7FE0 * marioGetPtr(void);
extern void PSVECSubtract(const Vec3_801E7FE0 * a, const Vec3_801E7FE0 * b, Vec3_801E7FE0 * ab);
extern void PSVECNormalize(const Vec3_801E7FE0 * src, Vec3_801E7FE0 * dst);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 m, s32 axis, f32 rad);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern f32 reviseAngle(f32 angle);

s32 func_801e7fe0(Evt801E7FE0 * evt, s32 isFirstCall);

s32 func_801e7fe0(Evt801E7FE0 * evt, s32 isFirstCall) {
    s32 arg = evtGetValue(evt, evt->pCurData[0]);
    Npc801E7FE0 * npc = evt->npc;

    if (isFirstCall != 0) {
        Vec3_801E7FE0 npcPos = npc->pos;
        Vec3_801E7FE0 marioPos = marioGetPtr()->pos;

        if (arg == 0) {
            Mtx34 transMtx;
            Mtx34 rotMtx;
            Vec3_801E7FE0 dir;

            marioPos.y += 20.0f;
            PSVECSubtract(&marioPos, &npcPos, &dir);
            PSVECNormalize(&dir, &dir);

            switch (npc->mode) {
                case 1:
                    PSMTXTrans(transMtx, dir.x, dir.y, dir.z);
                    if (npc->is3D == 0) {
                        PSMTXRotRad(rotMtx, 'z', 0.7853981852531433f);
                    } else {
                        PSMTXRotRad(rotMtx, 'x', 0.7853981852531433f);
                    }
                    PSMTXConcat(rotMtx, transMtx, transMtx);
                    dir.x = transMtx[0][3];
                    dir.y = transMtx[1][3];
                    dir.z = transMtx[2][3];
                    PSVECNormalize(&dir, &dir);
                    break;
                case 3:
                    PSMTXTrans(transMtx, dir.x, dir.y, dir.z);
                    if (npc->is3D == 0) {
                        PSMTXRotRad(rotMtx, 'z', 0.017453292f * reviseAngle(-45.0f));
                    } else {
                        PSMTXRotRad(rotMtx, 'x', 0.017453292f * reviseAngle(-45.0f));
                    }
                    PSMTXConcat(rotMtx, transMtx, transMtx);
                    dir.x = transMtx[0][3];
                    dir.y = transMtx[1][3];
                    dir.z = transMtx[2][3];
                    PSVECNormalize(&dir, &dir);
                    break;
            }

            npc->speed = 200.0f;
            npc->timer = 0.0f;
            npc->dir.x = dir.x;
            npc->dir.y = dir.y;
            npc->dir.z = dir.z;
        } else {
            npc->speed = 200.0f;
            npc->timer = 0.0f;
            npc->dir.x = -1.0f * npc->dir.x;
            npc->dir.y = -1.0f * npc->dir.y;
            npc->dir.z = -1.0f * npc->dir.z;
        }
    }

    if (npc->hitFloor != 0 || npc->hitWall != 0 || npc->hitCeil != 0) {
        return 2;
    }

    npc->timer = (f32)(npc->timer + npc->dt);
    npc->vel.x += npc->dir.x * (npc->speed * npc->dt);
    npc->vel.y += npc->dir.y * (npc->speed * npc->dt);
    npc->vel.z += npc->dir.z * (npc->speed * npc->dt);

    if (npc->timer > 5.0f) {
        return 2;
    }
    return 0;
}

}
