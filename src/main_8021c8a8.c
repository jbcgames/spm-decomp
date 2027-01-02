#include <common.h>
#include <wii/mtx.h>
typedef Vec3 Vec;

extern "C" {

typedef struct TileoidWork {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 nextState;
    /* 0x0C */ s32 surface;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 width;
    /* 0x18 */ f32 height;
    /* 0x1C */ u8 unk_1c[0x10];
    /* 0x2C */ Vec targetPos;
    /* 0x38 */ Vec moveDelta;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ f32 startAngle;
    /* 0x4C */ f32 targetAngle;
    /* 0x50 */ u8 unk_50[0xC];
    /* 0x5C */ f32 turnSpeed;
    /* 0x60 */ f32 moveSpeed;
    /* 0x64 */ f32 baseSpeed;
    /* 0x68 */ f32 moveAngle;
    /* 0x6C */ u8 unk_6c[0xC];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7c;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8c;
} TileoidWork;

typedef struct TileoidNpc {
    /* 0x000 */ u8 unk_000[0x10];
    /* 0x010 */ u32 flag0;
    /* 0x014 */ u8 unk_014[0xA0];
    /* 0x0B4 */ f32 rotX;
    /* 0x0B8 */ f32 rotY;
    /* 0x0BC */ f32 rotZ;
    /* 0x0C0 */ u8 unk_0c0[0x50];
    /* 0x110 */ u8 unk_110;
    /* 0x111 */ u8 unk_111[0x18F];
    /* 0x2A0 */ Vec position;
    /* 0x2AC */ u8 unk_2ac[0x40];
    /* 0x2EC */ s32 is3D;
    /* 0x2F0 */ u8 unk_2f0[0x15C];
    /* 0x44C */ f32 timer;
    /* 0x450 */ u8 unk_450[0xC];
    /* 0x45C */ f32 timerLimit;
    /* 0x460 */ u8 unk_460[0xC];
    /* 0x46C */ u32 flag46c;
    /* 0x470 */ u8 unk_470[0x98];
    /* 0x508 */ s32 moveDir;
    /* 0x50C */ u8 unk_50c[0x4];
    /* 0x510 */ TileoidWork * work;
    /* 0x514 */ u8 unk_514[0x78];
    /* 0x58C */ s32 unk_58c;
    /* 0x590 */ s32 unk_590;
} TileoidNpc;

typedef struct TileoidHit {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec normal;
    /* 0x24 */ Vec targetPos;
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ f32 unk_3c;
    /* 0x40 */ u8 unk_40[0x8];
} TileoidHit;

f32 reviseAngle(f32 angle);
f32 intplGetValue(s32 mode, f32 min, f32 max, s32 progress, s32 progressMax);
void npcSetAnim(TileoidNpc * npc, s32 animId, s32 flags);
void spsndSFXOn_3D(const char * name, Vec * pos);
s32 func_80176a10(void);
void func_80218888(TileoidNpc * npc);
void func_802189ac(TileoidNpc * npc);
s32 func_80218afc(TileoidNpc * npc);
s32 func_802197b4(TileoidNpc * npc, TileoidHit * hit, s32 arg2);
s32 func_80219ed4(TileoidNpc * npc, TileoidHit * hit);
s32 func_8021a35c(TileoidNpc * npc, TileoidHit * hit, s32 arg2);
s32 func_8021aa9c(TileoidNpc * npc, TileoidHit * hit);
s32 func_8021af44(TileoidNpc * npc, TileoidHit * hit, s32 arg2);
s32 func_8021b568(TileoidNpc * npc, TileoidHit * hit);
s32 func_8021ba18(TileoidNpc * npc, TileoidHit * hit, s32 arg2);
s32 func_8021c064(TileoidNpc * npc, TileoidHit * hit);
s32 func_8021c7ec(TileoidNpc * npc);

static inline void setRot(TileoidNpc * npc, f32 angle)
{
    TileoidWork * work = npc->work;
    if (npc->is3D == 0) {
        npc->unk_110 = 3;
        npc->rotZ = reviseAngle(angle);
    } else {
        npc->unk_110 = 2;
        npc->rotZ = work->unk_10;
        npc->rotX = reviseAngle(-angle);
    }
}

static inline void beginTurn(TileoidNpc * npc)
{
    TileoidWork * work = npc->work;
    work->state = 1000;
    PSVECSubtract(&work->targetPos, &npc->position, &work->moveDelta);
}

static inline void setupWallTargetH(TileoidNpc * npc, TileoidHit * hit)
{
    TileoidWork * work = npc->work;
    if (npc->is3D == 0) {
        work->unk_78 = 0;
    } else {
        work->unk_78 = 2;
    }
    work->targetPos = npc->position;
    if (npc->is3D == 0) {
        work->targetPos.x = hit->pos.x + hit->normal.x * (hit->unk_3c - 0.5f * work->width);
    } else {
        work->targetPos.z = hit->pos.z + hit->normal.z * (hit->unk_3c - 0.5f * work->width);
    }
}

static inline void setupWallTargetV(TileoidNpc * npc, TileoidHit * hit)
{
    TileoidWork * work = npc->work;
    work->unk_78 = 1;
    work->targetPos = npc->position;
    work->targetPos.y = hit->pos.y + hit->normal.y * (hit->unk_3c - 0.5f * work->height);
}

static inline s32 checkHitNpc(TileoidNpc * npc)
{
    TileoidWork * work = npc->work;
    if (!(npc->flag0 & 0x10000000) && npc->unk_58c == 0 && npc->unk_590 == 0) {
        work->unk_80 = 0;
    }
    if (func_80176a10() == 0 && work->unk_80 == 0 &&
        ((npc->flag0 & 0x10000000) || npc->unk_58c != 0 || npc->unk_590 != 0)) {
        work->unk_80 = 1;
        if (func_8021c7ec(npc) != 0) {
            return 1;
        }
    }
    return 0;
}

static inline s32 checkTimer(TileoidNpc * npc)
{
    if (npc->timer < npc->timerLimit) {
        return 0;
    }
    if (npc->flag46c & 8) {
        npc->flag46c &= ~8;
        npc->timerLimit = 0.1f;
        npc->timer = 0.0f;
        return 1;
    }
    return 0;
}

s32 func_8021c8a8(TileoidNpc * npc);
s32 func_8021c8a8(TileoidNpc * npc)
{
    TileoidHit hit;
    TileoidWork * work = npc->work;

    switch (work->state) {
        case 0:
            setRot(npc, 0.0f);
            work->startAngle = 0.0f;
            work->moveSpeed = work->baseSpeed;
            work->state = 10;
            work->surface = 0;
        case 10:
            if (work->unk_7c != 0) {
                if (work->moveAngle == 270.0f) {
                    if (func_80218afc(npc) != 0) {
                        goto reverse;
                    }
                    func_8021af44(npc, &hit, 1);
                    work->unk_8c = work->unk_84;
                    setupWallTargetH(npc, &hit);
                    work->moveAngle = 180.0f;
                    work->targetAngle = 270.0f;
                    work->nextState = 200;
                    beginTurn(npc);
                    goto stop_move;
                } else {
                    if (func_80218afc(npc) != 0) {
                        goto reverse;
                    }
                    func_8021ba18(npc, &hit, 1);
                    work->unk_8c = work->unk_84;
                    setupWallTargetH(npc, &hit);
                    work->moveAngle = 180.0f;
                    work->targetAngle = 90.0f;
                    work->nextState = 300;
                    beginTurn(npc);
                    goto stop_move;
                }
            }
            if (func_802197b4(npc, &hit, 1) == 0) {
                s32 edge = func_80219ed4(npc, &hit);
                if (edge == 1) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 0.0f;
                    npc->moveDir = 1;
                    work->targetAngle = 270.0f;
                    work->nextState = 200;
                    beginTurn(npc);
                } else if (edge == 2) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 0.0f;
                    npc->moveDir = -1;
                    work->targetAngle = 90.0f;
                    work->nextState = 300;
                    beginTurn(npc);
                } else {
                    func_802189ac(npc);
                }
                goto stop_move;
            }
            work->unk_8c = work->unk_84;
            if (checkHitNpc(npc) != 0) {
                goto reverse;
            }
            if (checkTimer(npc) != 0) {
                goto reverse;
            }
            break;

        case 100:
            setRot(npc, 180.0f);
            work->startAngle = 180.0f;
            work->moveSpeed = work->baseSpeed;
            work->state = 110;
            work->surface = 1;
        case 110: {
            s32 onCeiling = func_8021a35c(npc, &hit, 0);
            if (work->unk_7c != 0) {
                if (work->moveAngle == 270.0f) {
                    if (func_80218afc(npc) != 0) {
                        goto reverse;
                    }
                    func_8021af44(npc, &hit, 1);
                    work->unk_8c = work->unk_84;
                    setupWallTargetH(npc, &hit);
                    work->moveAngle = 0.0f;
                    work->targetAngle = 270.0f;
                    work->nextState = 200;
                    beginTurn(npc);
                    goto stop_move;
                } else {
                    if (func_80218afc(npc) != 0) {
                        goto reverse;
                    }
                    func_8021ba18(npc, &hit, 1);
                    work->unk_8c = work->unk_84;
                    setupWallTargetH(npc, &hit);
                    work->moveAngle = 0.0f;
                    work->targetAngle = 90.0f;
                    work->nextState = 300;
                    beginTurn(npc);
                    goto stop_move;
                }
            }
            if (onCeiling == 0) {
                s32 edge = func_8021aa9c(npc, &hit);
                if (edge == 1) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 180.0f;
                    npc->moveDir = -1;
                    work->targetAngle = 270.0f;
                    work->nextState = 200;
                    beginTurn(npc);
                } else if (edge == 2) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 180.0f;
                    npc->moveDir = 1;
                    work->targetAngle = 90.0f;
                    work->nextState = 300;
                    beginTurn(npc);
                } else {
                    func_802189ac(npc);
                }
                goto stop_move;
            }
            work->unk_8c = work->unk_84;
            if (checkHitNpc(npc) != 0) {
                goto reverse;
            }
            if (checkTimer(npc) != 0) {
                goto reverse;
            }
            break;
        }

        case 200:
            setRot(npc, 270.0f);
            work->startAngle = 270.0f;
            work->moveSpeed = work->baseSpeed;
            work->state = 210;
            work->surface = 2;
        case 210:
            if (work->moveAngle == 0.0f && npc->position.y < -50.0f) {
                goto reverse;
            }
            if (work->unk_7c != 0 && work->moveAngle == 0.0f) {
                func_802197b4(npc, &hit, 1);
                work->unk_8c = work->unk_84;
                setupWallTargetV(npc, &hit);
                work->moveAngle = 90.0f;
                work->targetAngle = 0.0f;
                work->nextState = 0;
                beginTurn(npc);
                goto stop_move;
            }
            if (work->unk_7c != 0 && work->moveAngle == 180.0f) {
                func_8021a35c(npc, &hit, 1);
                work->unk_8c = work->unk_84;
                setupWallTargetV(npc, &hit);
                work->moveAngle = 90.0f;
                work->targetAngle = 180.0f;
                work->nextState = 100;
                beginTurn(npc);
                goto stop_move;
            }
            if (func_8021af44(npc, &hit, 0) == 0) {
                s32 edge = func_8021b568(npc, &hit);
                if (edge == 1) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 270.0f;
                    npc->moveDir = 1;
                    work->targetAngle = 180.0f;
                    work->nextState = 100;
                    beginTurn(npc);
                } else if (edge == 2) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 270.0f;
                    npc->moveDir = -1;
                    work->targetAngle = 0.0f;
                    work->nextState = 0;
                    beginTurn(npc);
                } else {
                    func_802189ac(npc);
                }
                goto stop_move;
            }
            work->unk_8c = work->unk_84;
            if (checkHitNpc(npc) != 0) {
                goto reverse;
            }
            if (checkTimer(npc) != 0) {
                goto reverse;
            }
            break;

        case 300:
            setRot(npc, 90.0f);
            work->startAngle = 90.0f;
            work->moveSpeed = work->baseSpeed;
            work->state = 310;
            work->surface = 3;
        case 310:
            if (work->moveAngle == 0.0f && npc->position.y < -50.0f) {
                goto reverse;
            }
            if (work->unk_7c != 0 && work->moveAngle == 0.0f) {
                func_802197b4(npc, &hit, 1);
                work->unk_8c = work->unk_84;
                setupWallTargetV(npc, &hit);
                work->moveAngle = 270.0f;
                work->targetAngle = 0.0f;
                work->nextState = 0;
                beginTurn(npc);
                goto stop_move;
            }
            if (work->unk_7c != 0 && work->moveAngle == 180.0f) {
                func_8021a35c(npc, &hit, 1);
                work->unk_8c = work->unk_84;
                setupWallTargetV(npc, &hit);
                work->moveAngle = 270.0f;
                work->targetAngle = 180.0f;
                work->nextState = 100;
                beginTurn(npc);
                goto stop_move;
            }
            if (func_8021ba18(npc, &hit, 0) == 0) {
                s32 edge = func_8021c064(npc, &hit);
                if (edge == 1) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 90.0f;
                    npc->moveDir = -1;
                    work->targetAngle = 180.0f;
                    work->nextState = 100;
                    beginTurn(npc);
                } else if (edge == 2) {
                    work->unk_8c = work->unk_88;
                    npc->work->targetPos = hit.targetPos;
                    work->moveAngle = 90.0f;
                    npc->moveDir = 1;
                    work->targetAngle = 0.0f;
                    work->nextState = 0;
                    beginTurn(npc);
                } else {
                    func_802189ac(npc);
                }
                goto stop_move;
            }
            work->unk_8c = work->unk_84;
            if (checkHitNpc(npc) != 0) {
                goto reverse;
            }
            if (checkTimer(npc) != 0) {
                goto reverse;
            }
            break;

        case 1000: {
            f32 lim = 0.3f / work->turnSpeed;
            npc->timer = 0.0f;
            npc->timerLimit = lim;
        }
            if (__fabsf(work->startAngle - work->targetAngle) > 180.0f) {
                if (work->startAngle > work->targetAngle) {
                    work->startAngle -= 360.0f;
                } else {
                    work->startAngle += 360.0f;
                }
            }
            if (work->startAngle < work->targetAngle) {
                npcSetAnim(npc, 0x19, 1);
            } else {
                npcSetAnim(npc, 0x1a, 1);
            }
            spsndSFXOn_3D("0123456789012345678901234567890123\0SFX_E_NANOTAIRU_TURN1" + 0x23, &npc->position);
            work->surface = 4;
            work->state = 1010;
        case 1010: {
            f32 angle = intplGetValue(0, work->startAngle, work->targetAngle,
                                      (s32)(npc->timer * 1000.0f), (s32)(npc->timerLimit * 1000.0f));
            setRot(npc, angle);
            if (npc->timer >= npc->timerLimit) {
                npcSetAnim(npc, 1, 1);
                setRot(npc, work->targetAngle);
                func_80218888(npc);
                work->state = work->nextState;
            }
            goto stop_move;
        }

        case 10000:
            break;
    }

    return 0;

stop_move:
    work->moveSpeed = 0.0f;
    work->unk_7c = 0;
    return 1;

reverse:
    work->moveAngle = reviseAngle(work->moveAngle + 180.0f);
    npc->moveDir -= npc->moveDir * 2;
    return 2;
}

}
