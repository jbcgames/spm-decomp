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


#define F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define U32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define U8(p, off)  (*(u8  *)((u8 *)(p) + (off)))
#define S8(p, off)  (*(s8  *)((u8 *)(p) + (off)))
#define PTR(p, off) (*(u8 **)((u8 *)(p) + (off)))

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_801d4b34(u8 *arg);
void func_801d4b34(u8 *arg) {
    u8 *npc = PTR(arg, 0x388);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *p7 = npcGetPartById(npc, 7);
    f32 seg, grav, d, t;
    s32 i;
    Vec a, b;

    if (p1 == NULL || p7 == NULL) {
        return;
    }

    F32(p7, 0x8) = F32(npc, 0x2e0);
    F32(p7, 0xc) = F32(npc, 0x2e4);
    F32(p7, 0x10) = F32(npc, 0x2e8);

    seg = PSVECDistance((Vec *)(p1 + 0x8), (Vec *)(p7 + 0x8)) / 5.0f;
    if (seg < 15.0f) {
        seg = 15.0f;
    }

    grav = 0.0f;
    if (S32(npc, 0x514) == 0) {
        grav = 300.0f / (seg * seg);
    }

    {
        u8 *pa = npcGetPartById(npc, 1);
        u8 *pb = npcGetPartById(npc, 2);
        F32(pb, 0x8) = F32(pa, 0x8);
        F32(pb, 0xc) = F32(pa, 0xc);
        F32(pb, 0x10) = F32(pa, 0x10);
        F32(pb, 0xc) += 10.0f;
        U32(pb, 0x98) |= 0x80;
    }

    for (i = 2; i < 6; i++) {
        u8 *pa = npcGetPartById(npc, i);
        u8 *pb = npcGetPartById(npc, i + 1);
        a.x = F32(pa, 0x8);
        a.y = F32(pa, 0xc);
        a.z = F32(pa, 0x10);
        b.x = F32(pb, 0x8);
        b.y = F32(pb, 0xc) - grav;
        b.z = F32(pb, 0x10);

        d = PSVECDistance(&a, &b);
        if (d > 0.0f) {
            t = 1.0f - seg / d;
        } else {
            t = 1.0f;
        }
        b.x += (a.x - b.x) * t;
        b.y += (a.y - b.y) * t;
        b.z += (a.z - b.z) * t;
        if (b.y < F32(npc, 0x2e4)) {
            b.y = F32(npc, 0x2e4);
        }
        F32(pb, 0x8) = b.x;
        F32(pb, 0xc) = b.y;
        F32(pb, 0x10) = b.z;
    }

    for (i = 7; i > 3; i--) {
        u8 *pa = npcGetPartById(npc, i);
        u8 *pb = npcGetPartById(npc, i - 1);
        a.x = F32(pa, 0x8);
        a.y = F32(pa, 0xc);
        a.z = F32(pa, 0x10);
        b.x = F32(pb, 0x8);
        b.y = F32(pb, 0xc) - grav;
        b.z = F32(pb, 0x10);

        d = PSVECDistance(&a, &b);
        if (d > 0.0f) {
            t = 1.0f - seg / d;
        } else {
            t = 1.0f;
        }
        b.x += (a.x - b.x) * t;
        b.y += (a.y - b.y) * t;
        b.z += (a.z - b.z) * t;
        if (b.y < F32(npc, 0x2e4)) {
            b.y = F32(npc, 0x2e4);
        }
        F32(pb, 0x8) = b.x;
        F32(pb, 0xc) = b.y;
        F32(pb, 0x10) = b.z;
    }

    for (i = 7; i > 1; i--) {
        u8 *p = npcGetPartById(npc, i);
        if (S32(npc, 0x2ec) == 0) {
            F32(p, 0x10) -= 0.1f * (f32)i;
        } else {
            F32(p, 0x8) += 0.1f * (f32)i;
        }
    }
}
