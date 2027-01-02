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
extern u8 *npcGetPartById(u8 *, s32);
extern s32 spsndSFXOn_3D(const char *, Vec *);
extern void spsndSetSfxPlayerPos(s32, Vec *);
extern void spsndSFXOff(s32);
extern f32 reviseAngle(f32);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_8021f4e8(u8 *evt);

s32 func_8021f4e8(u8 *evt) {
    u8 *mario = marioGetPtr();
    u8 *npc = PTR(evt, 0x168);
    u8 *p1 = npcGetPartById(npc, 1);
    f32 ang1 = (f32)S32(npc, 0x510);
    f32 ang2 = (f32)S32(npc, 0x514);
    f32 deg = 0.017453292f;
    Vec v;

    if (S32(npc, 0x534) == 0) {
        F32(npc, 0x518) = 150.0f;
        F32(npc, 0x528) = 0.0f;
        S32(npc, 0x534) = 1;
        S32(npc, 0x538) = spsndSFXOn_3D("SFX_E_NINJA_SYURIKEN_THROW1", (Vec *)(npc + 0x2a0));
    }

    if (S32(npc, 0x538) != -1) {
        spsndSetSfxPlayerPos(S32(npc, 0x538), (Vec *)(npc + 0x2a0));
    }

    if (S32(npc, 0x51c) == 1) {
        u8 *p = npcGetPartById(npc, 1);
        if (1.0f + F32(npc, 0x44c) >= F32(npc, 0x45c)) {
            U32(p, 0x2c) |= 6U;
            if ((S32(npc, 0x524) & 2) == 0) {
                U32(npc, 0x88) |= 0x80U;
            } else {
                U32(npc, 0x88) &= ~0x80U;
            }
            S32(npc, 0x524)++;
        }
        if (F32(npc, 0x44c) >= F32(npc, 0x45c)) {
            U32(npc, 0x88) &= ~0x80U;
            U32(npc, 8) |= 0x80000000U;
        }
        return 0;
    }

    if (S32(npc, 0x51c) == 2 && S32(npc, 0x520) == 0) {
        u8 *m;
        u8 *p;
        spsndSFXOff(S32(npc, 0x538));
        S32(npc, 0x538) = -1;
        U32(p1, 0x2c) |= 6U;
        m = marioGetPtr();
        F32(npc, 0x2a0) = F32(m, 0x5c) + (f32)S32(npc, 0x53c);
        F32(npc, 0x2a4) = F32(m, 0x60) + (f32)S32(npc, 0x540);
        F32(npc, 0x2a8) = F32(m, 0x64) + (f32)S32(npc, 0x544);
        p = npcGetPartById(npc, 1);
        if (1.0f + F32(npc, 0x44c) >= F32(npc, 0x45c)) {
            U32(p, 0x2c) |= 6U;
            if ((S32(npc, 0x524) & 2) == 0) {
                U32(npc, 0x88) |= 0x80U;
            } else {
                U32(npc, 0x88) &= ~0x80U;
            }
            S32(npc, 0x524)++;
        }
        if (F32(npc, 0x44c) >= F32(npc, 0x45c)) {
            U32(npc, 0x88) &= ~0x80U;
            U32(npc, 8) |= 0x80000000U;
        }
        return 0;
    }

    if (U32(npc, 0x40c) || U32(npc, 0x408) || U32(npc, 0x410)) {
        F32(npc, 0x45c) = 3.0f;
        F32(npc, 0x44c) = 0.0f;
        S32(npc, 0x51c) = 1;
        spsndSFXOn_3D("SFX_E_NINJA_SYURIKEN_HIT1", (Vec *)(npc + 0x2a0));
        spsndSFXOff(S32(npc, 0x538));
        S32(npc, 0x538) = -1;
        return 0;
    }

    if (U32(npc, 0x46c) & 0x80000U) {
        spsndSFXOff(S32(npc, 0x538));
        S32(npc, 0x538) = -1;
        F32(npc, 0x45c) = 3.0f;
        F32(npc, 0x44c) = 0.0f;
        S32(npc, 0x53c) = (s32)(F32(npc, 0x2a0) - F32(mario, 0x5c));
        S32(npc, 0x540) = (s32)(F32(npc, 0x2a4) - F32(mario, 0x60));
        S32(npc, 0x544) = (s32)(F32(npc, 0x2a8) - F32(mario, 0x64));
        S32(npc, 0x51c) = 2;
    }

    if (S32(npc, 0x2ec) == 0) {
        F32(npc, 0x3f0) = F32(npc, 0x444) * (F32(npc, 0x518) * (f32)sin((f64)(deg * ang1)));
        F32(npc, 0x3f4) = F32(npc, 0x444) * (F32(npc, 0x518) * -(f32)cos((f64)(deg * ang1)));
        F32(npc, 0x3f8) = 0.0f;
        F32(npc, 0xbc) = reviseAngle(1920.0f * F32(npc, 0x444) + F32(npc, 0xbc));
    } else {
        f32 sa1 = (f32)sin((f64)(deg * ang1));
        f32 sa2 = (f32)sin((f64)(deg * ang2));
        f32 ca1, ca2;
        F32(npc, 0x3f0) = F32(npc, 0x444) * (F32(npc, 0x518) * (sa2 * sa1));
        ca1 = (f32)cos((f64)(deg * ang1));
        sa2 = (f32)sin((f64)(deg * ang2));
        F32(npc, 0x3f4) = F32(npc, 0x444) * (F32(npc, 0x518) * (sa2 * -ca1));
        ca2 = (f32)cos((f64)(deg * ang2));
        F32(npc, 0x3f8) = F32(npc, 0x444) * (F32(npc, 0x518) * ca2);
        F32(npc, 0xb4) = reviseAngle(1920.0f * F32(npc, 0x444) + F32(npc, 0xb4));
    }

    F32(npc, 0x528) += F32(npc, 0x3f0);
    F32(npc, 0x528) += F32(npc, 0x3f4);
    F32(npc, 0x528) += F32(npc, 0x3f8);
    v.x = F32(npc, 0x528);
    v.y = F32(npc, 0x528);
    v.z = F32(npc, 0x528);
    if (PSVECMag(&v) > 1000.0f) {
        spsndSFXOff(S32(npc, 0x538));
        S32(npc, 0x538) = -1;
        U32(npc, 8) |= 0x80000000U;
    }

    return 0;
}
