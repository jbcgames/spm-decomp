#define PSVECAdd PSVECAdd_unused
#define PSVECScale PSVECScale_unused
#define PSVECSubtract PSVECSubtract_unused
#define PSVECCrossProduct PSVECCrossProduct_unused
#define PSVECNormalize PSVECNormalize_unused
#define hitCheckVecFilter hitCheckVecFilter_unused
#define hitBindUpdate hitBindUpdate_unused
#include <common.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>
#include <wii/mtx.h>
#undef hitCheckVecFilter
#undef hitBindUpdate
#undef PSVECAdd
#undef PSVECScale
#undef PSVECSubtract
#undef PSVECCrossProduct
#undef PSVECNormalize

extern "C" {
void PSVECAdd(const Vec3 *, const Vec3 *, Vec3 *);
void PSVECScale(const Vec3 *, Vec3 *, f32);
void PSVECSubtract(const Vec3 *, const Vec3 *, Vec3 *);
void PSVECCrossProduct(const Vec3 *, const Vec3 *, Vec3 *);
void PSVECNormalize(const Vec3 *, Vec3 *);

typedef struct {
    u16 f00;           // 0x00
    s16 f02;           // 0x02
    Vec3 axisX;        // 0x04
    Vec3 axisY;        // 0x10
    Vec3 axisZ;        // 0x1c
    Vec3 pos;          // 0x28
    u8 pad34[0x14];    // 0x34
    Vec3 vel;          // 0x48
    f32 f54;           // 0x54
    f32 speed;         // 0x58
    Vec3 dir[2];       // 0x5c, 0x68
    Vec3 off[2];       // 0x74, 0x80
    f32 f8c;           // 0x8c
    f32 angle;         // 0x90
} Rel19f00Work;

typedef struct {
    u32 f00;           // 0x00 (0x70)
    u32 mask;          // 0x04 (0x74)
    u32 f08;           // 0x08 (0x78)
    Vec3 start;        // 0x0c (0x7c)
    Vec3 dir;          // 0x18 (0x88)
    Vec3 hitPos;       // 0x24 (0x94)
    Vec3 hitNorm;      // 0x30 (0xa0)
    f32 dist;          // 0x3c (0xac)
    u8 pad40[8];       // 0x40 (0xb0)
} Rel19f00HitArg;

extern Rel19f00Work *lbl_80f65008;
extern const f32 lbl_80ccfae8[];
extern const char lbl_80ccfa08[];
extern Vec3 lbl_80ccf8d4;

s32 func_80c5ed80(EvtEntry *, f32);
s32 func_80c5f230(void);
f32 marioGameGetSpeedScale(void);
HitObj *hitCheckVecFilter(Rel19f00HitArg *, void *);
void func_80c5ecc0(void);
void func_80c5e57c(void);
void hitBindUpdate(const char *);
void func_80c5e6c4(void);
void func_80c5f50c(EvtEntry *, s32);

s32 func_80c5f7fc(EvtEntry *evt, s32 isFirstCall);

s32 func_80c5f7fc(EvtEntry *evt, s32 isFirstCall) {
    MarioWork *mp = marioGetPtr();
    f32 step;
    s32 r25;
    s32 r19;
    u32 mask;
    Vec3 tmpVec;
    Vec3 prevPos;
    s32 done;
    s32 res;

    if (isFirstCall) {
        Vec3 objPos;
        *(f32 *)((u8 *)mp + 0x148) = lbl_80ccfae8[1];
        *(f32 *)((u8 *)mp + 0x154) = lbl_80ccfae8[1];
        *(f32 *)((u8 *)mp + 0x3d0) = lbl_80ccfae8[1];
        lbl_80f65008->f00 = 1;
        lbl_80f65008->speed = lbl_80ccfae8[1];
        if (lbl_80f65008->f02 == 0) {
            evt->tempS[0] = 0;
        } else {
            evt->tempS[0] = 11;
        }
        lbl_80f65008->f00 &= ~2;
        lbl_80f65008->f54 = lbl_80ccfae8[1];
        mapObjGetPos(lbl_80ccfa08 + 0x64, &objPos);
        *(f32 *)((u8 *)mp + 0x8c) = *(f32 *)((u8 *)mp + 0x5c) - objPos.x;
        *(f32 *)((u8 *)mp + 0x90) = *(f32 *)((u8 *)mp + 0x60) - lbl_80ccfae8[0];
        *(f32 *)((u8 *)mp + 0x94) = *(f32 *)((u8 *)mp + 0x64) - objPos.z;
        *(f32 *)((u8 *)mp + 0x60) = lbl_80ccfae8[0];
        mapGrpFlagOn(0, lbl_80ccfa08 + 0x6d, 1);
        if (lbl_80f65008->f02 == 0) {
            mapGrpFlagOff(0, lbl_80ccfa08 + 0x74, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0x7e, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0x88, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0x92, 1);
        } else {
            mapGrpFlagOff(0, lbl_80ccfa08 + 0x9c, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0xa6, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0xb0, 1);
            mapGrpFlagOff(0, lbl_80ccfa08 + 0xba, 1);
        }
    }

    if (*(u16 *)((u8 *)mp + 0x2c) == 0x49) {
        return 0;
    }

    if (lbl_80f65008->speed < lbl_80ccfae8[0x50 / 4]) {
        lbl_80f65008->speed += lbl_80ccfae8[0x50 / 4] / (f32)gp->fps;
        if (lbl_80f65008->speed > lbl_80ccfae8[0x50 / 4]) {
            lbl_80f65008->speed = lbl_80ccfae8[0x50 / 4];
        }
    }

    step = (lbl_80ccfae8[0x1c / 4] * lbl_80f65008->speed) / (f32)gp->fps;
    r25 = func_80c5ed80(evt, step);
    r19 = func_80c5f230();
    mask = !marioCheck3d() ? 0x20000000U : 0x40000000U;

    prevPos = lbl_80f65008->pos;
    PSVECScale(&lbl_80f65008->vel, &tmpVec, step);
    PSVECAdd(&lbl_80f65008->pos, &tmpVec, &lbl_80f65008->pos);

    if (r19 != 0) {
        Vec3 grav = { 0.0f, 0.0f, 0.0f };
        Vec3 pts[2];
        HitObj *hit;
        s32 i;

        grav.y = lbl_80ccfae8[0x54 / 4] * marioGameGetSpeedScale();

        for (i = 0; i < 2; i++) {
            Rel19f00HitArg hitArg;

            pts[i] = lbl_80f65008->pos;
            PSVECScale(&lbl_80f65008->axisX, &tmpVec, lbl_80f65008->off[i].x);
            PSVECAdd(&pts[i], &tmpVec, &pts[i]);
            PSVECScale(&lbl_80f65008->axisY, &tmpVec, lbl_80f65008->off[i].y);
            PSVECAdd(&pts[i], &tmpVec, &pts[i]);
            PSVECScale(&lbl_80f65008->axisZ, &tmpVec, lbl_80f65008->off[i].z);
            PSVECAdd(&pts[i], &tmpVec, &pts[i]);

            hitArg.start = pts[i];
            PSVECScale(&lbl_80f65008->dir[i], &tmpVec, lbl_80ccfae8[0x58 / 4]);
            PSVECAdd(&hitArg.start, &tmpVec, &hitArg.start);
            hitArg.dir = lbl_80f65008->dir[i];
            hitArg.dist = lbl_80ccfae8[0x5c / 4];
            hitArg.mask = mask;

            hit = hitCheckVecFilter(&hitArg, (void *)func_80c5ecc0);
            if (hit != NULL) {
                if (!marioCheck3d()) {
                    if (strncmp(hitGetName(hit), lbl_80ccfa08 + 0xc4, 7) == 0) {
                        PSVECScale(&lbl_80f65008->dir[i], &tmpVec, -(lbl_80f65008->f8c - lbl_80ccfae8[0]));
                    } else {
                        PSVECScale(&lbl_80f65008->dir[i], &tmpVec, -lbl_80f65008->f8c);
                    }
                } else {
                    if (strncmp(hitGetName(hit), lbl_80ccfa08 + 0xcc, 7) == 0) {
                        PSVECScale(&lbl_80f65008->dir[i], &tmpVec, -(lbl_80f65008->f8c - lbl_80ccfae8[0]));
                    } else {
                        PSVECScale(&lbl_80f65008->dir[i], &tmpVec, -(lbl_80f65008->f8c - lbl_80ccfae8[0x60 / 4]));
                    }
                }
                PSVECAdd(&hitArg.hitPos, &tmpVec, &pts[i]);
                *(HitObj **)((u8 *)mp + 0x1c4) = hit;
                *(u32 *)((u8 *)mp + 0x0c) |= 0x40000000;
            } else {
                PSVECAdd(&grav, &pts[i], &pts[i]);
                {
                    Vec3 d = lbl_80ccf8d4;
                    tmpVec = d;
                }
                PSVECAdd(&lbl_80f65008->dir[i], &tmpVec, &lbl_80f65008->dir[i]);
                PSVECNormalize(&lbl_80f65008->dir[i], &lbl_80f65008->dir[i]);
            }
        }

        PSVECSubtract(&pts[0], &pts[1], &lbl_80f65008->axisX);
        PSVECNormalize(&lbl_80f65008->axisX, &lbl_80f65008->axisX);
        PSVECCrossProduct(&lbl_80f65008->axisZ, &lbl_80f65008->axisX, &lbl_80f65008->axisY);
        PSVECNormalize(&lbl_80f65008->axisY, &lbl_80f65008->axisY);

        Vec3 newPos;
        newPos = pts[1];
        PSVECScale(&lbl_80f65008->axisX, &tmpVec, -lbl_80f65008->off[1].x);
        PSVECAdd(&newPos, &tmpVec, &newPos);
        PSVECScale(&lbl_80f65008->axisY, &tmpVec, -lbl_80f65008->off[1].y);
        PSVECAdd(&newPos, &tmpVec, &newPos);
        PSVECScale(&lbl_80f65008->axisZ, &tmpVec, -lbl_80f65008->off[1].z);
        PSVECAdd(&newPos, &tmpVec, &newPos);
        lbl_80f65008->pos = newPos;

        if (lbl_80f65008->f02 == 0) {
            lbl_80f65008->vel = lbl_80f65008->axisX;
        } else {
            PSVECScale(&lbl_80f65008->axisX, &lbl_80f65008->vel, lbl_80ccfae8[0x0c / 4]);
        }
    }

    if (lbl_80f65008->f02 == 0) {
        lbl_80f65008->angle -= lbl_80ccfae8[0x64 / 4];
        if (lbl_80f65008->angle < lbl_80ccfae8[1]) {
            lbl_80f65008->angle += lbl_80ccfae8[0x68 / 4];
        }
    } else {
        lbl_80f65008->angle += lbl_80ccfae8[0x64 / 4];
        if (lbl_80f65008->angle >= lbl_80ccfae8[0x68 / 4]) {
            lbl_80f65008->angle -= lbl_80ccfae8[0x68 / 4];
        }
    }

    func_80c5e57c();
    hitBindUpdate(lbl_80ccfa08 + 0x52);
    hitBindUpdate(lbl_80ccfa08 + 0x5b);

    *(f32 *)((u8 *)mp + 0x5c) += lbl_80f65008->pos.x - prevPos.x;
    *(f32 *)((u8 *)mp + 0x60) += lbl_80f65008->pos.y - prevPos.y;
    *(f32 *)((u8 *)mp + 0x64) += lbl_80f65008->pos.z - prevPos.z;

    if (r25 == 0) {
        *(Vec3 *)((u8 *)mp + 0x1364) = lbl_80f65008->axisX;
        *(Vec3 *)((u8 *)mp + 0x1370) = lbl_80f65008->axisY;
        *(Vec3 *)((u8 *)mp + 0x137c) = lbl_80f65008->axisZ;
    }

    func_80c5e6c4();

    done = 0;
    if (lbl_80f65008->f02 == 0) {
        if (lbl_80f65008->pos.x >= lbl_80ccfae8[0x6c / 4]) {
            done = 1;
            res = 2;
        } else if (lbl_80f65008->pos.z > lbl_80ccfae8[0x70 / 4] && lbl_80f65008->pos.x >= lbl_80ccfae8[1]) {
            done = 1;
            res = 1;
        }
    } else {
        if (lbl_80f65008->pos.x <= lbl_80ccfae8[0x74 / 4]) {
            done = 1;
            res = 0;
        }
    }

    if (done != 0) {
        func_80c5f50c(evt, res);
        return 2;
    }

    {
        s32 finished;
        f32 rem;
        mapCheckAnimation(lbl_80ccfa08 + 0x6d, &finished, &rem);
        if (finished != 0) {
            mapPlayAnimationLv(lbl_80ccfa08 + 0x6d, 0, 0);
        }
    }

    return 0;
}

}
