#include <common.h>

extern "C" {

typedef struct Npc801F8578 {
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
    u8 pad_448[0x508 - 0x448];
    s32 dir;           // 0x508
    u8 pad_50c[0x528 - 0x50c];
    f32 minX;          // 0x528
    f32 maxX;          // 0x52c
    u8 pad_530[0x538 - 0x530];
    f32 maxZ;          // 0x538
    f32 minZ;          // 0x53c
    s32 moveDir;       // 0x540
    s32 unk_544;       // 0x544
    s32 targetY;       // 0x548
    s32 yState;        // 0x54c
    u8 pad_550[0x58c - 0x550];
    s32 unk_58c;       // 0x58c
    s32 unk_590;       // 0x590
} Npc801F8578;

typedef struct Evt801F8578 {
    u8 pad_00[0xc0];
    s32 unk_c0;        // 0xc0
    u8 pad_c4[0x168 - 0xc4];
    Npc801F8578 * npc; // 0x168
} Evt801F8578;

extern s32 func_80176a10(void);
extern s32 func_801b24c0(Npc801F8578 * npc);
extern void func_801f7ab4(Npc801F8578 * npc);

static inline s32 checkTrigger801F8578(Evt801F8578 * evt, Npc801F8578 * npc) {
    if (func_80176a10() == 0 && evt->unk_c0 == 0 &&
        ((npc->flags10 & 0x10000000) || npc->unk_58c != 0 || npc->unk_590 != 0)) {
        evt->unk_c0 = 1;
        if (func_801b24c0(npc) == 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_801f8578(Evt801F8578 * evt);

s32 func_801f8578(Evt801F8578 * evt) {
    Npc801F8578 * npc = evt->npc;
    f32 targetY = (f32)npc->targetY;
    s32 yState = npc->yState;

    if (yState != 0) {
        if (yState == 1) {
            if (npc->posY < targetY) {
                npc->yState = 2;
            } else if (npc->posY > targetY) {
                npc->yState = 3;
            } else {
                npc->yState = 0;
            }
        } else if (yState == 2) {
            npc->velY = npc->speed * npc->dt;
            if (npc->posY >= targetY) {
                npc->posY = targetY;
                npc->yState = 0;
            }
            return 2;
        } else if (yState == 3) {
            npc->velY = -npc->speed * npc->dt;
            if (npc->posY <= targetY) {
                npc->posY = targetY;
                npc->yState = 0;
            }
            return 2;
        }
    }

    if (!(npc->flags10 & 0x10000000) && npc->unk_58c == 0 && npc->unk_590 == 0) {
        evt->unk_c0 = 0;
    }

    if (checkTrigger801F8578(evt, npc)) {
        func_801f7ab4(npc);
    }

    if (npc->is3D == 0) {
        if (npc->moveDir == 4) {
            npc->moveDir = 0;
        }
        if (npc->moveDir == 5) {
            npc->moveDir = 1;
        }
        if (npc->posX < npc->minX) {
            npc->moveDir = 0;
            npc->dir = 1;
        }
        if (npc->posX > npc->maxX) {
            npc->moveDir = 1;
            npc->dir = -1;
        }
    } else {
        if (npc->moveDir == 0) {
            npc->moveDir = 4;
        }
        if (npc->moveDir == 1) {
            npc->moveDir = 5;
        }
        if (npc->posZ < npc->minZ) {
            npc->moveDir = 4;
            npc->dir = 1;
        }
        if (npc->posZ > npc->maxZ) {
            npc->moveDir = 5;
            npc->dir = -1;
        }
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
