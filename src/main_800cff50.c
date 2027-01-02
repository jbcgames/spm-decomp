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

extern void func_80063198(void *a);
extern void func_800631ac(void *a);
extern void func_80061eb8(void *a, s32 b, void *c, void *d, void *e, s32 f, void *g, void *h, s32 i, f32 *j, f32 *k, f32 f1, f32 f2);
extern s32 camCheck3d(s32 camId);
extern u8 *marioGetPtr(void);
extern f32 func_801318f8(void);
extern void sincosf(f32 a, f32 *s, f32 *c);
extern void animPoseRelease(s32 id);
extern void effDelete(u8 *eff);
extern s32 animGroupBaseAsync(const char *name, s32 a, s32 b);
extern s32 animPoseEntry(const char *name, s32 a);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetAnim(s32 id, const char *anim, s32 a);
extern f32 animPoseGetLoopTimes(s32 id);
extern f32 dispCalcZ(Vec *pos);
extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void *param, f32 z);
extern void func_800d0330(s32 camId, void *param);

void func_800cff50(u8 *eff);
void func_800cff50(u8 *eff) {
    u8 *w = PTR(eff, 0xc);
    Vec pos;
    u8 *w2;
    u8 tmpBuf[0x1c];
    f32 outX, outY;
    f32 s, c;
    Vec scaled;
    u8 dummy1[4], dummy2[4], dummy3[4], dummy4[4], dummy5[4];
    u8 *mario;
    f32 arr1[4] = { 3.0f, 5.0f, 10.0f, 4.0f };
    f32 arr2[4] = { 5.0f, 5.0f, 5.0f, 5.0f };
    f32 v1, v2;
    s16 ry;

    pos.x = F32(w, 0x0);
    pos.y = F32(w, 0x4);
    pos.z = F32(w, 0x8);

    w2 = PTR(eff, 0xc);
    U8(w2, 0x15) = 0;

    func_80063198(tmpBuf);
    func_800631ac(tmpBuf);
    func_80061eb8(tmpBuf, 0, dummy1, dummy2, dummy3, 0, dummy4, dummy5, 0, &outX, &outY, 0.0f, 0.5f);

    S16(w2, 0x16) = (s16)outX;
    ry = (s16)outY;
    S16(w2, 0x18) = ry;
    if ((f32)ry == -90.0f || ry == 180) {
        if (camCheck3d(5) == 0) {
            U8(w2, 0x15) ^= 1;
        }
    }

    mario = marioGetPtr();
    v1 = arr1[S8(mario, 0x38)];
    v2 = arr2[S8(mario, 0x38)];
    if ((U32(mario, 0x0) & 0x02000000) != 0) {
        v1 = 0.4f * v1;
        v2 = 0.4f * v1;
    }

    PSVECScale((Vec *)(mario + 0x1370), &scaled, func_801318f8() * 0.5f + v1);
    PSVECAdd((Vec *)(mario + 0x5c), &scaled, &pos);

    sincosf(F32(mario, 0x170), &s, &c);
    PSVECScale((Vec *)(mario + 0x1364), &scaled, -s * v2);
    PSVECAdd(&pos, &scaled, &pos);
    PSVECScale((Vec *)(mario + 0x137c), &scaled, -c * v2);
    PSVECAdd(&pos, &scaled, &pos);

    F32(w, 0x0) = pos.x;
    F32(w, 0x4) = pos.y;
    F32(w, 0x8) = pos.z;

    if ((U16(eff, 0x0) & 4) != 0) {
        U16(eff, 0x0) &= ~4;
        if (S32(w, 0x10) != -1) {
            animPoseRelease(S32(w, 0x10));
        }
        effDelete(eff);
        return;
    }

    switch (U8(w, 0x14)) {
        case 0:
            if (animGroupBaseAsync("EFF_counter", 0, 0) != 0) {
                S32(w, 0x10) = animPoseEntry("EFF_counter", 0);
                animPoseSetFlagF0On(S32(w, 0x10), 0x60000000);
                animPoseSetAnim(S32(w, 0x10), "M_1", 1);
                U8(w, 0x14)++;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(S32(w, 0x10)) >= 1.0f) {
                animPoseSetAnim(S32(w, 0x10), "M_2", 1);
                U8(w, 0x14)++;
            }
            break;
        case 2:
            if (animPoseGetLoopTimes(S32(w, 0x10)) >= 1.0f) {
                animPoseSetAnim(S32(w, 0x10), "M_3", 1);
                U8(w, 0x14)++;
            }
            /* fallthrough */
        case 3:
            if (animPoseGetLoopTimes(S32(w, 0x10)) >= 1.0f) {
                if (S32(w, 0x10) != -1) {
                    animPoseRelease(S32(w, 0x10));
                }
                effDelete(eff);
                return;
            }
            break;
    }

    dispEntry(5, 0xa, func_800d0330, eff, dispCalcZ(&pos));
}
