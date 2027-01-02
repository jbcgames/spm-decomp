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

extern s32 marioCheck3d(void);
extern s32 irand(s32);
extern f32 reviseAngle(f32);
extern f32 angleABf(f32, f32, f32, f32);
extern s32 func_801f54f8(u8 *, u8 *);
extern f64 sin(f64);

s32 func_801f58d8(u8 *evt);

s32 func_801f58d8(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *w = PTR(npc, 0x510);
    f32 dt = F32(npc, 0x444);
    f32 deg = 0.017453292f;
    Mtx mx, my, mz, mt, m;

    F32(w, 0x70c) += 1.0f;

    if (!marioCheck3d()) {
        if (F32(npc, 0x45c) <= F32(npc, 0x44c)) {
            F32(npc, 0x45c) = 3.0f;
            F32(npc, 0x44c) = 0.0f;
            F32(w, 0x700) = reviseAngle(F32(w, 0x700) + (f32)(irand(0x78) - 0x3c));
            F32(w, 0x704) = 0.0f;
        } else if (U32(npc, 0x40c) || U32(npc, 0x408) || U32(npc, 0x410)) {
            F32(w, 0x70c) = 0.0f;
            F32(w, 0x700) = reviseAngle(180.0f + F32(w, 0x700) + (f32)(irand(10) - 5));
            F32(w, 0x704) = 0.0f;
        } else if (func_801f54f8(w, npc)) {
            F32(w, 0x700) = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(w, 0x694), F32(w, 0x698));
            F32(w, 0x704) = 0.0f;
        }
    } else {
        if (F32(npc, 0x45c) <= F32(npc, 0x44c)) {
            F32(npc, 0x45c) = 3.0f;
            F32(npc, 0x44c) = 0.0f;
            F32(w, 0x700) = reviseAngle(F32(w, 0x700) + (f32)(irand(0x78) - 0x3c));
            F32(w, 0x704) = reviseAngle(F32(w, 0x704) + (f32)(irand(0x78) - 0x3c));
        } else if (U32(npc, 0x40c) || U32(npc, 0x408) || U32(npc, 0x410)) {
            F32(w, 0x70c) = 0.0f;
            F32(w, 0x700) = reviseAngle(180.0f + F32(w, 0x700) + (f32)(irand(10) - 5));
            F32(w, 0x704) = -90.0f;
        } else if (func_801f54f8(w, npc)) {
            F32(w, 0x700) = angleABf(F32(npc, 0x2a8), F32(npc, 0x2a4), F32(w, 0x69c), F32(w, 0x698));
            F32(w, 0x704) = angleABf(F32(npc, 0x2a8), F32(npc, 0x2a0), F32(w, 0x69c), F32(w, 0x694)) - 180.0f;
            if (F32(npc, 0x2a8) > F32(w, 0x69c)) {
                F32(w, 0x704) += 180.0f;
            }
        }
    }

    PSMTXRotRad(mx, 'x', 0.0f);
    PSMTXRotRad(my, 'y', deg * F32(w, 0x704));
    PSMTXRotRad(mz, 'z', deg * (F32(w, 0x700) - 90.0f));
    PSMTXIdentity(m);
    PSMTXTrans(mt, F32(w, 0x708) * dt, 2.0f * F32(w, 0x708) * dt * (f32)sin((f64)(deg * F32(w, 0x70c))), 0.0f);
    PSMTXConcat(mt, m, m);
    PSMTXConcat(mz, m, m);
    PSMTXConcat(my, m, m);
    PSMTXConcat(mx, m, m);

    if (S32(npc, 0x2f8) == 1) {
        F32(npc, 0x3f0) = m[0][3];
        F32(npc, 0x3f4) = m[1][3];
        F32(npc, 0x3f8) = m[2][3];
    }

    return 2;
}
