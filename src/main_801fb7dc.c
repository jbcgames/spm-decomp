#include <common.h>

extern "C" {

typedef struct Npc801FB7DC {
    u8 pad_00[0xb4];
    f32 rotX;        // 0xb4
    f32 rotY;        // 0xb8
    f32 rotZ;        // 0xbc
    u8 pad_c0[0x2a0 - 0xc0];
    f32 posX;        // 0x2a0
    f32 posY;        // 0x2a4
    f32 posZ;        // 0x2a8
    u8 pad_2ac[0x2ec - 0x2ac];
    s32 is3D;        // 0x2ec
    u8 pad_2f0[0x3b4 - 0x2f0];
    f32 angle;       // 0x3b4
    f32 speed;       // 0x3b8
    u8 pad_3bc[0x3f0 - 0x3bc];
    f32 velX;        // 0x3f0
    f32 velY;        // 0x3f4
    f32 velZ;        // 0x3f8
    u8 pad_3fc[0x408 - 0x3fc];
    s32 hitWall;     // 0x408
    u8 pad_40c[0x444 - 0x40c];
    f32 dt;          // 0x444
    u8 pad_448[0x508 - 0x448];
    s32 dir;         // 0x508
    s32 unk_50c;     // 0x50c
    s32 returning;   // 0x510
    s32 ownerId;     // 0x514
    s32 caught;      // 0x518
    s32 startX;      // 0x51c
    s32 startZ;      // 0x520
    s32 unk_524;     // 0x524
    s32 unk_528;     // 0x528
    s32 done;        // 0x52c
} Npc801FB7DC;

typedef struct Evt801FB7DC {
    u8 pad_00[0x168];
    Npc801FB7DC * npc;
} Evt801FB7DC;

extern Npc801FB7DC * npcIdToPtr(s32 id);
extern void * npcGetPartById(Npc801FB7DC * npc, s32 partId);
extern f32 reviseAngle(f32 angle);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_801fb7dc(Evt801FB7DC * evt);

s32 func_801fb7dc(Evt801FB7DC * evt) {
    Npc801FB7DC * npc = evt->npc;
    Npc801FB7DC * owner = npcIdToPtr(npc->ownerId);
    f32 startCoord;
    f32 curCoord;
    f32 rotSpeed;

    npcGetPartById(npc, 1);

    if (npc->unk_528 != 0) {
        if (npc->hitWall != 0) {
            npc->done = 1;
            return 2;
        }
    } else {
        if (npc->is3D == 0) {
            startCoord = (f32)npc->startX;
            curCoord = npc->posX;
        } else {
            startCoord = (f32)npc->startZ;
            curCoord = npc->posZ;
        }

        if (npc->returning == 0) {
            f32 diff = __fabsf(startCoord - curCoord);
            if (150.0f < diff) {
                npc->returning = 1;
                npc->angle = reviseAngle(180.0f + npc->angle);
            }
        } else {
            s32 invalid = 1;
            if (owner != NULL && owner->unk_524 == 0) {
                invalid = 0;
            }
            if (invalid == 0) {
                if (npc->dir == 1) {
                    if (35.0f + startCoord >= curCoord - 1.0f) {
                        if (owner != NULL && owner->startZ == 0) {
                            owner->startZ = 1;
                        }
                    }
                    if (20.0f + startCoord >= curCoord - 1.0f) {
                        if (owner != NULL) {
                            npc->caught = 1;
                            return 2;
                        }
                    }
                } else {
                    if (startCoord - 35.0f <= 1.0f + curCoord) {
                        if (owner != NULL && owner->startZ == 0) {
                            owner->startZ = 1;
                        }
                    }
                    if (startCoord - 20.0f <= 1.0f + curCoord) {
                        if (owner != NULL) {
                            npc->caught = 1;
                            return 2;
                        }
                    }
                }
            }
        }

        if (npc->hitWall != 0) {
            if (npc->returning == 0) {
                npc->angle = reviseAngle(180.0f + npc->angle);
                npc->returning = 1;
            } else {
                npc->done = 1;
                return 2;
            }
        }
    }

    if (npc->dir == 1) {
        rotSpeed = 1920.0f;
    } else {
        rotSpeed = -1920.0f;
    }

    rotSpeed *= npc->dt;
    if (npc->is3D == 0) {
        npc->rotZ = reviseAngle(npc->rotZ + rotSpeed);
    } else {
        npc->rotX = reviseAngle(npc->rotX + rotSpeed);
    }

    npc->velX = npc->dt * (npc->speed * (f32)sin(0.017453292f * npc->angle));
    npc->velY = 0.0f;
    npc->velZ = npc->dt * (npc->speed * -(f32)cos(0.017453292f * npc->angle));

    return 0;
}

}
