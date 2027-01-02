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
extern s32 marioCheck3d(void);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 compAngle(f32, f32);
extern f32 reviseAngle(f32);
extern f64 sqrt(f64);
extern f64 atan2(f64, f64);
extern f64 fabs(f64);
extern u8 *npcGetPartById(u8 *, s32);
extern u8 *camGetPtr(s32);

s32 func_801d86d4(u8 *evt);

s32 func_801d86d4(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    Vec mpos = *(Vec *)(mario + 0x5c);
    Vec v1, v2;
    s32 doAim = 0;
    u8 *p1;
    u8 *p2;

    if (!marioCheck3d()) {
        mpos.z = F32(npc, 0x2a8);
        F32(npc, 0x518) = 0.0f;
    }

    switch (S32(npc, 0x51c)) {
        case 0:
            doAim = 0;
            break;
        case 1:
            doAim = 0;
            F32(npc, 0x518) = 0.0f;
            F32(npc, 0x514) = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a8), mpos.x, mpos.z);
            if (F32(npc, 0x2bc) != F32(npc, 0x2a0) ||
                F32(npc, 0x2c0) != F32(npc, 0x2a4) ||
                F32(npc, 0x2c4) != F32(npc, 0x2a8)) {
                doAim = 1;
                v2 = *(Vec *)(npc + 0x2bc);
                v1 = *(Vec *)(npc + 0x2a0);
            }
            break;
        case 2: {
            f32 a = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a8), mpos.x, mpos.z);
            doAim = 1;
            F32(npc, 0x518) += compAngle(F32(npc, 0x514), a);
            F32(npc, 0x514) = a;
            if (360.0f <= (f32)fabs((f64)F32(npc, 0x518))) {
                U32(npc, 0x398) |= 1U;
                S32(npc, 0x510) = 2;
                S32(npc, 0x51c) = 0;
                doAim = 0;
            } else {
                v2 = *(Vec *)(npc + 0x2a0);
                v1 = mpos;
            }
            break;
        }
    }

    if (doAim) {
        Vec dv;
        f32 xz;
        PSVECSubtract(&v1, &v2, &dv);
        xz = (f32)sqrt((f64)(dv.x * dv.x + dv.z * dv.z));
        F32(npc, 0x528) = reviseAngle(57.29578f * (f32)atan2((f64)xz, (f64)-dv.y));
        F32(npc, 0x52c) = reviseAngle(57.29578f * (f32)atan2((f64)dv.x, (f64)-dv.z));

        if (F32(npc, 0x528) >= 0.0f && F32(npc, 0x528) < 60.0f) {
            F32(npc, 0x528) = 60.0f;
        } else if (F32(npc, 0x528) >= 120.0f && F32(npc, 0x528) < 180.0f) {
            F32(npc, 0x528) = 120.0f;
        } else if (F32(npc, 0x528) >= 180.0f && F32(npc, 0x528) < 240.0f) {
            F32(npc, 0x528) = 240.0f;
        } else if (F32(npc, 0x528) >= 300.0f && F32(npc, 0x528) < 360.0f) {
            F32(npc, 0x528) = 300.0f;
        }

        if (!marioCheck3d()) {
            F32(npc, 0x52c) = (F32(npc, 0x52c) < 180.0f) ? 110.0f : 250.0f;
        }
    }

    if (S32(npc, 0x520) != 0) {
        F32(npc, 0x538) = F32(npc, 0x530);
        F32(npc, 0x53c) = F32(npc, 0x534);

        if (fabs((f64)compAngle(F32(npc, 0x528), F32(npc, 0x530))) < 4.0) {
            F32(npc, 0x530) = F32(npc, 0x528);
        } else if (compAngle(F32(npc, 0x528), F32(npc, 0x530)) < 0.0f) {
            F32(npc, 0x530) += 4.0f;
            if (compAngle(F32(npc, 0x528), F32(npc, 0x530)) > 0.0f) {
                F32(npc, 0x530) = F32(npc, 0x528);
            }
        } else {
            F32(npc, 0x530) -= 4.0f;
            if (compAngle(F32(npc, 0x528), F32(npc, 0x530)) < 0.0f) {
                F32(npc, 0x530) = F32(npc, 0x528);
            }
        }

        if (fabs((f64)compAngle(F32(npc, 0x52c), F32(npc, 0x534))) < 4.0) {
            F32(npc, 0x534) = F32(npc, 0x52c);
        } else if (compAngle(F32(npc, 0x52c), F32(npc, 0x534)) < 0.0f) {
            F32(npc, 0x534) += 4.0f;
            if (compAngle(F32(npc, 0x52c), F32(npc, 0x534)) > 0.0f) {
                F32(npc, 0x534) = F32(npc, 0x52c);
            }
        } else {
            F32(npc, 0x534) -= 4.0f;
            if (compAngle(F32(npc, 0x52c), F32(npc, 0x534)) < 0.0f) {
                F32(npc, 0x534) = F32(npc, 0x52c);
            }
        }
    }

    S32(npc, 0x524) = 0;
    if (F32(npc, 0x530) == F32(npc, 0x528) &&
        F32(npc, 0x534) == F32(npc, 0x52c) &&
        F32(npc, 0x538) == F32(npc, 0x530) &&
        F32(npc, 0x53c) == F32(npc, 0x534)) {
        S32(npc, 0x524) = 1;
    }

    p1 = npcGetPartById(npc, 1);
    F32(PTR(p1, 0x388), 0xb8) = -F32(camGetPtr(5), 0x180);
    p2 = npcGetPartById(npc, 2);
    U8(p2, 0x120) = 1;
    F32(p2, 0xec) = 28.0f;
    F32(npc, 0x4bc) = 28.0f;
    F32(p2, 0xc4) = 90.0f - F32(npc, 0x530);
    F32(p2, 0xc8) = 180.0f - F32(npc, 0x534);
    return 2;
}
