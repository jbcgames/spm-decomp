#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
extern void PSVECAdd(const Vec *, const Vec *, Vec *);
extern void PSVECSubtract(const Vec *, const Vec *, Vec *);
extern void PSVECScale(const Vec *, Vec *, f32);
extern void PSVECNormalize(const Vec *, Vec *);
extern f32 PSVECMag(const Vec *);
extern f32 PSVECDistance(const Vec *, const Vec *);
extern f32 PSVECSquareDistance(const Vec *, const Vec *);
extern f32 PSVECDotProduct(const Vec *, const Vec *);
extern void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
extern void PSMTXIdentity(Mtx);
extern void PSMTXCopy(const Mtx, Mtx);
extern void PSMTXConcat(const Mtx, const Mtx, Mtx);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXTransApply(const Mtx, Mtx, f32, f32, f32);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void PSMTXScaleApply(const Mtx, Mtx, f32, f32, f32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXRotAxisRad(Mtx, const Vec *, f32);
extern void PSMTXMultVec(const Mtx, const Vec *, Vec *);


#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 compAngle(f32, f32);
extern f32 reviseAngle(f32);
extern f32 distABf(f32, f32, f32, f32);
extern void func_801e4540(Vec *, Vec *, f32 *, f32 *);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_801fee90(u8 *evt);

s32 func_801fee90(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    u8 *w = PTR(npc, 0x518);
    f32 deg = 0.017453292f;
    f32 base;
    f32 ang;
    f32 diff;
    f32 dist;
    f32 curDist;
    Vec tgt;
    Vec vel;

    if (S32(w, 0x36d0) != 0) {
        U32(npc, 8) &= ~0x1000U;
        U32(npc, 0x398) |= 0x20000U;
        return 0;
    }

    if (F32(npc, 0x45c) != 0.0f && F32(npc, 0x45c) <= F32(npc, 0x44c)) {
        S32(w, 0x36d0) = 1;
        return 0;
    }

    switch (S32(npc, 0x510)) {
        case 0: base = 180.0f; break;
        case 1: base = 360.0f; break;
        case 2: base = 90.0f; break;
        default: base = 270.0f; break;
    }

    if (S32(npc, 0x2ec) == 0) {
        ang = angleABf(F32(npc, 0x2e0), F32(npc, 0x2e4), F32(mario, 0x5c), F32(mario, 0x60));
        dist = distABf(F32(npc, 0x2e0), F32(npc, 0x2e4), F32(mario, 0x5c), F32(mario, 0x60));
    } else {
        ang = angleABf(F32(npc, 0x2e8), F32(npc, 0x2e4), F32(mario, 0x64), F32(mario, 0x60));
        dist = distABf(F32(npc, 0x2e8), F32(npc, 0x2e4), F32(mario, 0x64), F32(mario, 0x60));
    }

    diff = compAngle(base, ang);
    if (diff < -75.0f) {
        diff = -75.0f;
    } else if (diff > 75.0f) {
        diff = 75.0f;
    }
    ang = reviseAngle(diff + base);

    if (dist < F32(w, 0x36c4)) {
        dist = F32(w, 0x36c4);
    } else if (dist > F32(w, 0x36c0)) {
        dist = F32(w, 0x36c0);
    }

    if (S32(npc, 0x2ec) == 0) {
        tgt.x = F32(npc, 0x2e0) + dist * (f32)sin((f64)(deg * ang));
        tgt.y = F32(npc, 0x2e4) - dist * (f32)cos((f64)(deg * ang));
        tgt.z = F32(npc, 0x2e8);
        F32(w, 0x366c) = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), tgt.x, tgt.y);
        F32(w, 0x3670) = 90.0f;
        curDist = distABf(F32(npc, 0x2e0), F32(npc, 0x2e4), F32(npc, 0x2a0), F32(npc, 0x2a4));
    } else {
        tgt.x = F32(npc, 0x2e0);
        tgt.y = F32(npc, 0x2e4) - dist * (f32)cos((f64)(deg * ang));
        tgt.z = F32(npc, 0x2e8) + dist * (f32)sin((f64)(deg * ang));
        func_801e4540((Vec *)(npc + 0x2a0), &tgt, &F32(w, 0x366c), &F32(w, 0x3670));
        curDist = distABf(F32(npc, 0x2e8), F32(npc, 0x2e4), F32(npc, 0x2a8), F32(npc, 0x2a4));
    }

    F32(w, 0x3654) = F32(w, 0x3660);

    if (curDist < F32(w, 0x36c0) || F32(w, 0x36d4) != ang) {
        f32 spd = F32(w, 0x3654) * F32(npc, 0x444);
        f32 th = deg * F32(w, 0x366c);
        f32 ph = deg * F32(w, 0x3670);
        vel.x = spd * (f32)sin((f64)th) * (f32)sin((f64)ph);
        vel.y = -spd * (f32)cos((f64)th);
        vel.z = spd * (f32)sin((f64)th) * (f32)cos((f64)ph);
        PSVECAdd((Vec *)(w + 0x36a8), &vel, (Vec *)(w + 0x36a8));
        if (S32(npc, 0x2ec) == 0) {
            F32(npc, 0x2a8) = F32(w, 0x36a4);
        }
    }

    F32(w, 0x36d4) = ang;
    {
        f32 v = 12.0f * (curDist / 60.0f);
        if (v < 12.0f) {
            v = 12.0f;
        } else if (v > 12.0f) {
            v = 12.0f;
        }
        F32(w, 0x36ec) = v;
    }

    return 0;
}
