#include <common.h>

extern "C" {

typedef struct Vec3_B49C {
    f32 x;
    f32 y;
    f32 z;
} Vec3_B49C;

typedef struct Mario8024B49C {
    u8 pad_00[0x5c];
    Vec3_B49C pos;   // 0x5c
} Mario8024B49C;

typedef struct Npc8024B49C {
    u8 pad_00[0x2a0];
    Vec3_B49C pos;   // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;        // 0x2ec
    u8 pad_2f0[0x100];
    Vec3_B49C vel;   // 0x3f0
    u8 pad_3fc[0xc];
    s32 hitWall;     // 0x408
    s32 hitFloor;    // 0x40c
    s32 hitCeil;     // 0x410
    u8 pad_414[0x30];
    f32 dt;          // 0x444
    u8 pad_448[0xc0];
    s32 dir;         // 0x508
    u8 pad_50c[0x8];
    Vec3_B49C dirVec; // 0x514
    f32 speed;       // 0x520
    f32 timer;       // 0x524
    s32 unk_528;     // 0x528
} Npc8024B49C;

typedef struct Evt8024B49C {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x150];
    Npc8024B49C * npc; // 0x168
} Evt8024B49C;

extern s32 evtGetValue(Evt8024B49C * evt, s32 expr);
extern Mario8024B49C * marioGetPtr(void);
extern void PSVECSubtract(const Vec3_B49C * a, const Vec3_B49C * b, Vec3_B49C * ab);
extern f32 PSVecMag(const Vec3_B49C * v);
extern void PSVECNormalize(const Vec3_B49C * src, Vec3_B49C * unit);

s32 func_8024b49c(Evt8024B49C * evt, s32 isFirstCall);

s32 func_8024b49c(Evt8024B49C * evt, s32 isFirstCall) {
    s32 mode = evtGetValue(evt, evt->pCurData[0]);
    Npc8024B49C * npc = evt->npc;

    if (isFirstCall != 0) {
        Vec3_B49C npcPos = npc->pos;
        Vec3_B49C marioPos = marioGetPtr()->pos;

        if (npc->unk_528 == 0) {
            if (mode == 0) {
                Vec3_B49C dir;
                marioPos.y += 20.0f;
                PSVECSubtract(&marioPos, &npcPos, &dir);
                dir.y = 0.0f;
                if (npc->is3D == 0) {
                    dir.z = 0.0f;
                }
                if (PSVecMag(&dir) > 0.0f) {
                    PSVECNormalize(&dir, &dir);
                } else if (npc->is3D == 0) {
                    Vec3_B49C tmp = { 0.0f, 0.0f, 0.0f };
                    tmp.x = (f32)npc->dir;
                    dir.x = tmp.x;
                    dir.y = tmp.y;
                    dir.z = tmp.z;
                } else {
                    Vec3_B49C tmp = { 0.0f, 0.0f, 0.0f };
                    tmp.z = (f32)npc->dir;
                    dir.x = tmp.x;
                    dir.y = tmp.y;
                    dir.z = tmp.z;
                }
                npc->timer = 0.0f;
                npc->dirVec.x = dir.x;
                npc->dirVec.y = dir.y;
                npc->dirVec.z = dir.z;
                npc->speed = 140.0f;
            } else {
                npc->speed = 140.0f;
                npc->timer = 0.0f;
                npc->dirVec.x = -1.0f * npc->dirVec.x;
                npc->dirVec.y = -1.0f * npc->dirVec.y;
                npc->dirVec.z = -1.0f * npc->dirVec.z;
            }
        }
        npc->unk_528 = 1;
    }

    if (npc->hitFloor != 0 || npc->hitWall != 0 || npc->hitCeil != 0) {
        return 2;
    }

    npc->timer += npc->dt;
    npc->vel.x += npc->dirVec.x * (npc->speed * npc->dt);
    npc->vel.y += npc->dirVec.y * (npc->speed * npc->dt);
    npc->vel.z += npc->dirVec.z * (npc->speed * npc->dt);

    if (npc->timer > 5.0f) {
        return 2;
    }
    return 0;
}

}
