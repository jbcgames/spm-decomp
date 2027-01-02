#include <common.h>

extern "C" {

typedef struct Npc801F7F4C {
    u8 pad_00[0x10];
    u32 flags10;       // 0x10
    u8 pad_14[0x2a0 - 0x14];
    f32 posX;          // 0x2a0
    f32 posY;          // 0x2a4
    f32 posZ;          // 0x2a8
    u8 pad_2ac[0x2ec - 0x2ac];
    s32 is3D;          // 0x2ec
    u8 pad_2f0[0x3b8 - 0x2f0];
    f32 speed;         // 0x3b8
    u8 pad_3bc[0x3f0 - 0x3bc];
    f32 velX;          // 0x3f0
    f32 velY;          // 0x3f4
    f32 velZ;          // 0x3f8
    u8 pad_3fc[0x444 - 0x3fc];
    f32 dt;            // 0x444
    u8 pad_448[0x450 - 0x448];
    f32 timer;         // 0x450
    u8 pad_454[0x460 - 0x454];
    f32 duration;      // 0x460
    u8 pad_464[0x508 - 0x464];
    s32 dir;           // 0x508
    u8 pad_50c[0x528 - 0x50c];
    f32 minX;          // 0x528
    f32 maxX;          // 0x52c
    f32 maxY;          // 0x530
    f32 minY;          // 0x534
    f32 maxZ;          // 0x538
    f32 minZ;          // 0x53c
    s32 moveDir;       // 0x540
    u8 pad_544[0x58c - 0x544];
    s32 unk_58c;       // 0x58c
    s32 unk_590;       // 0x590
} Npc801F7F4C;

typedef struct Evt801F7F4C {
    u8 pad_00[0xc0];
    s32 unk_c0;        // 0xc0
    u8 pad_c4[0x168 - 0xc4];
    Npc801F7F4C * npc; // 0x168
} Evt801F7F4C;

extern f32 frand(f32 max);
extern s32 irand(s32 max);
extern s32 func_80176a10(void);
extern s32 func_801b24c0(Npc801F7F4C * npc);
extern void func_801f7ab4(Npc801F7F4C * npc);

static inline s32 checkTrigger801F7F4C(Evt801F7F4C * evt, Npc801F7F4C * npc) {
    if (func_80176a10() == 0 && evt->unk_c0 == 0 &&
        ((npc->flags10 & 0x10000000) || npc->unk_58c != 0 || npc->unk_590 != 0)) {
        evt->unk_c0 = 1;
        if (func_801b24c0(npc) == 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_801f7f4c(Evt801F7F4C * evt);

s32 func_801f7f4c(Evt801F7F4C * evt) {
    Npc801F7F4C * npc = evt->npc;

    if (npc->timer >= npc->duration) {
        npc->duration = 5.0f + frand(3.0f);
        npc->timer = 0.0f;
        if (npc->is3D == 0) {
            npc->moveDir = irand(3);
        } else {
            npc->moveDir = irand(5);
        }
    }

    if (!(npc->flags10 & 0x10000000) && npc->unk_58c == 0 && npc->unk_590 == 0) {
        evt->unk_c0 = 0;
    }

    if (checkTrigger801F7F4C(evt, npc)) {
        func_801f7ab4(npc);
    }

    if (npc->posX < npc->minX) {
        if (npc->is3D == 0) {
            npc->dir = 1;
        }
        npc->moveDir = 0;
    }
    if (npc->posX > npc->maxX) {
        if (npc->is3D == 0) {
            npc->dir = -1;
        }
        npc->moveDir = 1;
    }
    if (npc->posY > npc->maxY) {
        npc->moveDir = 2;
    }
    if (npc->posY < npc->minY) {
        npc->moveDir = 3;
    }
    if (npc->posZ < npc->minZ) {
        if (npc->is3D == 1) {
            npc->dir = 1;
        }
        npc->moveDir = 4;
    }
    if (npc->posZ > npc->maxZ) {
        if (npc->is3D == 1) {
            npc->dir = -1;
        }
        npc->moveDir = 5;
    }

    npc->velX = 0.0f;
    npc->velY = 0.0f;
    npc->velZ = 0.0f;

    switch (npc->moveDir) {
        case 0:
            npc->velX = npc->speed * npc->dt;
            break;
        case 1:
            npc->velX = -npc->speed * npc->dt;
            break;
        case 2:
            npc->velY = -npc->speed * npc->dt;
            break;
        case 3:
            npc->velY = npc->speed * npc->dt;
            break;
        case 4:
            npc->velZ = npc->speed * npc->dt;
            break;
        case 5:
            npc->velZ = -npc->speed * npc->dt;
            break;
    }

    return 2;
}

}
