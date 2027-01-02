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

extern u8 *npcGetPartById(u8 *, s32);
extern u8 *npcIdToPtr(s32);
extern f32 reviseAngle(f32);
extern void func_800b0418(u8 *, s32);
extern void effDelete(u8 *);
extern f64 sin(f64);

s32 func_80212898(u8 *evt);

s32 func_80212898(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *eff = PTR(npc, 0x538);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *parent;
    Vec zero;
    f32 d;

    if (S32(npc, 0x540) == 0) {
        S32(npc, 0x544) = 0;
        F32(npc, 0x47c) = 0.0f;
        F32(npc, 0x480) = 0.0f;
        F32(npc, 0x484) = 0.0f;
        S32(npc, 0x548) = 0;
        S32(npc, 0x540) = 1;
    } else if (S32(npc, 0x540) == 10) {
        F32(npc, 0x464) = 0.3f;
        F32(npc, 0x454) = 0.0f;
        S32(npc, 0x508) = -S32(npc, 0x508);
        F32(npc, 0x3b4) = reviseAngle(90.0f * (f32)S32(npc, 0x508));
        S32(npc, 0x540) = 20;
    } else if (S32(npc, 0x540) == 100) {
        S32(npc, 0x2f8) = 12;
        S32(npc, 0x508) = -S32(npc, 0x508);
        F32(npc, 0x3b4) = reviseAngle(90.0f * (f32)S32(npc, 0x508));
        F32(npc, 0x47c) = 0.0f;
        F32(npc, 0x480) = 0.0f;
        F32(npc, 0x484) = 0.0f;
        S32(npc, 0x540) = 1;
    }

    parent = npcIdToPtr(S32(npc, 0x524));
    if (parent != NULL && S32(parent, 0x518) == 1 && S32(npc, 0x544) == 0) {
        S32(npc, 0x544) = 1;
        S32(npc, 0x53c) = 1;
    }

    if (S32(npc, 0x540) == 20) {
        if (F32(npc, 0x464) <= F32(npc, 0x454)) {
            S32(npc, 0x540) = 30;
        }
        return 0;
    }

    if (S32(npc, 0x540) == 30) {
        S32(npc, 0x540) = 50;
        PTR(npc, 0x538) = NULL;
        if (eff != NULL) {
            func_800b0418(eff, 1);
        }
    } else if (S32(npc, 0x540) == 40) {
        S32(npc, 0x540) = 50;
        PTR(npc, 0x538) = NULL;
        if (eff != NULL) {
            func_800b0418(eff, 0);
        }
    } else if (S32(npc, 0x540) == 50) {
        return 2;
    }

    if (S32(npc, 0x544) != 0) {
        f32 move = (f32)sin((f64)(0.017453292f * F32(npc, 0x3b4))) * (f32)S32(npc, 0x54c) * F32(npc, 0x444);
        if (S32(npc, 0x2ec) == 0) {
            F32(npc, 0x3f0) = move;
            F32(npc, 0x3f4) = 0.0f;
            F32(npc, 0x3f8) = 0.0f;
            F32(npc, 0x47c) += move;
        } else {
            F32(npc, 0x3f0) = 0.0f;
            F32(npc, 0x3f4) = 0.0f;
            F32(npc, 0x3f8) = move;
            F32(npc, 0x484) += move;
        }
    }

    if (S32(npc, 0x548) == 0) {
        if (S32(npc, 0x53c) != 0) {
            U32(p1, 0x30) &= ~0x80000800U;
            U32(p1, 0x2c) &= ~6U;
        } else {
            U32(p1, 0x30) |= 0x80000800U;
            U32(p1, 0x2c) |= 6U;
        }
    }

    if (S32(npc, 0x53c) == 0) {
        parent = npcIdToPtr(S32(npc, 0x524));
        if (parent == NULL || S32(parent, 0x51c) == 0) {
            PTR(npc, 0x538) = NULL;
            if (eff != NULL) {
                effDelete(eff);
            }
            return 2;
        }
    }

    if (U32(npc, 0x408) != 0) {
        S32(npc, 0x540) = 40;
        return 0;
    }

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    d = PSVECDistance(&zero, (Vec *)(npc + 0x47c));
    if (d >= 400.0f && S32(npc, 0x548) == 0) {
        U32(p1, 0x2c) |= 6U;
        PTR(npc, 0x538) = NULL;
        if (eff != NULL) {
            func_800b0418(eff, 1);
        }
        S32(npc, 0x548) = 1;
    }

    return (d >= 500.0f) ? 2 : 0;
}
