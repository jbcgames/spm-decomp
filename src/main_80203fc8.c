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

extern f32 angleABf(f32, f32, f32, f32);
extern void sincosf(f32, f32 *, f32 *);
extern u8 *func_800c63a0(s32, s32, f32, f32, f32, f32);
extern void effSetName(u8 *, const char *);
extern s32 spsndSFXOn_3D(const char *, Vec *);
extern u8 *effNameToPtr(const char *);
extern u8 *marioGetPtr(void);
extern void effSoftDelete(u8 *);
extern void spsndSFXOff(s32);
extern void func_8023b38c(s32, s32);
extern s32 marioCheck3d(void);
extern void func_800c7610(u8 *, Vec *);
extern void func_800c7744(u8 *, Mtx);
extern f32 func_800c7848(u8 *, s32, Mtx, Mtx);
extern s32 func_8012b090(void);
extern f32 func_801318bc(void);
extern void func_801cc150(s32, s32, Vec *, s32, s32, s32);
extern u8 *func_80141e30(Vec *, s32, s32, f32, f32, f32, f32);
extern u8 *caseCheckHitObj(u8 *);
extern void func_800c75c8(u8 *, s32);
extern u8 *func_801641e4(Vec *, Vec *, f32);
extern void func_801644d8(u8 *);

s32 func_80203fc8(u8 *evt, s32 isFirst);

s32 func_80203fc8(u8 *evt, s32 isFirst) {
    u8 *npc = PTR(evt, 0x168);
    u8 *eff;
    s32 is2d;

    if (isFirst) {
        f32 ang, s, c, rot;
        u8 *e, *e2;
        if (S32(npc, 0x2ec) == 0) {
            ang = angleABf(0.0f, 0.0f, (S32(npc, 0x508) > 0) ? 1.0f : -1.0f, 0.0f);
        } else {
            ang = angleABf(0.0f, 0.0f, 0.0f, (S32(npc, 0x508) > 0) ? 1.0f : -1.0f);
        }
        sincosf(ang, &s, &c);
        s *= 40.0f;
        c *= 40.0f;
        e = func_800c63a0(8, 0, F32(npc, 0x2a0) + s, 16.5f + F32(npc, 0x2a4), F32(npc, 0x2a8) + c, 1.0f);
        PTR(evt, 0x74) = e;
        S16(PTR(e, 0xc), 0x42) = 1;
        e2 = PTR(PTR(e, 0xc), 0x4c);
        if (e2 != NULL) {
            S16(PTR(e2, 0xc), 0x42) = 1;
        }
        effSetName(PTR(evt, 0x74), "eneKpaFire");
        rot = (S32(npc, 0x508) > 0) ? 180.0f : 0.0f;
        if (S32(npc, 0x2ec) == 1) {
            rot += 90.0f;
        }
        F32(PTR(PTR(evt, 0x74), 0xc), 0x44) = rot;
        e2 = PTR(PTR(PTR(evt, 0x74), 0xc), 0x4c);
        if (e2 != NULL) {
            F32(PTR(e2, 0xc), 0x44) = rot;
        }
        F32(evt, 0x78) = 0.2f;
        S32(npc, 0x52c) = spsndSFXOn_3D("SFX_E_KOOPA_FLAME1", (Vec *)(npc + 0x2a0));
        S32(evt, 0x7c) = 0;
    }

    eff = effNameToPtr("eneKpaFire");
    S32(marioGetPtr(), 0x200) = 0;

    if (!(U32(npc, 8) & 1)) {
        effSoftDelete(eff);
        spsndSFXOff(S32(npc, 0x52c));
        S32(npc, 0x52c) = -1;
        return 2;
    }

    if (S32(evt, 0x7c) != 0) {
        if (eff == NULL) {
            return 2;
        }
    } else {
        if (S32(npc, 0x51c) <= 0) {
            effSoftDelete(eff);
            func_8023b38c(S32(npc, 0x52c), 500);
            S32(npc, 0x52c) = -1;
            S32(evt, 0x7c) = 1;
        } else {
            S32(npc, 0x51c)--;
        }
    }

    is2d = (S32(npc, 0x2ec) == 0);
    if (F32(evt, 0x78) > 0.0f) {
        F32(evt, 0x78) -= F32(npc, 0x444);
        if (F32(evt, 0x78) < 0.0f) {
            F32(evt, 0x78) = 0.0f;
        }
    }
    if (F32(evt, 0x78) > 0.0f) {
        return 0;
    }

    if (S32(npc, 0x2ec) == 0 && marioCheck3d()) {
        return 0;
    }
    if (S32(npc, 0x2ec) == 1 && !marioCheck3d()) {
        return 0;
    }

    if (eff != NULL) {
        u8 *mario = marioGetPtr();
        u8 *w = PTR(eff, 0xc);
        Vec v1;
        Mtx mtx1, mtx2;
        s32 i;
        u8 *p = w + 0x58;

        func_800c7610(eff, &v1);
        func_800c7744(eff, mtx1);

        for (i = 1; i < S32(eff, 8); i++, p += 0x58) {
            if (S16(p, 0x40) == 0 && S32(p, 0x38) > 0x20) {
                f32 rad = func_800c7848(eff, i, mtx1, mtx2);
                if (rad >= 7.0f) {
                    Vec fpos;
                    Vec q, out;
                    u8 *obj;
                    fpos.x = mtx2[0][3];
                    fpos.y = mtx2[1][3];
                    fpos.z = mtx2[2][3];
                    if (mario != NULL && (U32(mario, 0) & 1) &&
                        ((U32(npc, 8) & 0x200) || F32(mario, 0x48) == 0.0f) &&
                        func_8012b090() != 0) {
                        Vec mpos = *(Vec *)(mario + 0x5c);
                        Vec dv;
                        mpos.y += 0.5f * func_801318bc();
                        PSVECSubtract(&mpos, &fpos, &dv);
                        if (is2d) {
                            dv.z = 0.0f;
                        }
                        if (PSVECMag(&dv) <= rad) {
                            s32 dmg = 20;
                            if (S32(npc, 0x49c) == 0x13b) {
                                dmg = 2;
                            } else if (S32(npc, 0x49c) == 0x13c) {
                                dmg = 8;
                            }
                            func_801cc150(0, 0, &fpos, 0, dmg, 4);
                        }
                    }

                    if (S32(mario, 0x200) == 0) {
                        u8 *h = func_80141e30(&v1, 1, is2d, mtx2[0][3], mtx2[1][3], mtx2[2][3], rad);
                        if (h != NULL) {
                            u8 *c = caseCheckHitObj(h);
                            if (c != NULL && S32(c, 4) != 0xc) {
                                c = NULL;
                            }
                            if (c == NULL) {
                                func_800c75c8(eff, i);
                            }
                            PTR(mario, 0x200) = h;
                        }
                    }

                    q.x = mtx2[0][3];
                    q.y = mtx2[1][3];
                    q.z = mtx2[2][3];
                    obj = func_801641e4(&q, &out, rad);
                    if (obj != NULL) {
                        func_801644d8(obj);
                    }
                }
            }
        }
    }

    return 0;
}
