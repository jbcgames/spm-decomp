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

extern void func_8005fc48(s32 a, f32 x, f32 y);
extern void func_8005f82c(s32 id, Mtx mtx, f32 frame);

void func_80253b18(s32 camId, u8 *eff);
void func_80253b18(s32 camId, u8 *eff) {
    u8 *w = PTR(eff, 0xc);
    Mtx baseMtx, tmpMtx;
    s32 i;
    (void)camId;

    PSMTXTrans(baseMtx, F32(w, 0x0), F32(w, 0x4), F32(w, 0x8));
    PSMTXScale(tmpMtx, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);

    i = 0;
    if (S32(w, 0x5c) == 0) {
        i = 1;
        if (S32(w, 0x60) == 0) {
            i = 2;
            if (S32(w, 0x64) == 0) {
                i = 3;
                if (S32(w, 0x68) == 0) {
                    i = 4;
                    if (S32(w, 0x6c) == 0) {
                        i = 5;
                        if (S32(w, 0x70) == 0) {
                            i = 6;
                        }
                    }
                }
            }
        }
    }

    PSMTXTrans(tmpMtx, F32(w, 0x88), 0.0f, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, tmpMtx);

    for (; i < 7; i++) {
        s32 d = S32(w, 0x5c + i * 4);
        func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
        func_8005f82c(S32(w, 0x20 + i * 4), tmpMtx, (f32)(S32(w, 0x40) - 1));
    }

    func_8005fc48(0, 0.0f, 0.0f);
    func_8005f82c(S32(w, 0x3c), tmpMtx, (f32)(S32(w, 0x40) - 1));

    i = 0;
    if (S32(w, 0x78) == 0) {
        i = 1;
        if (S32(w, 0x7c) == 0) {
            i = 2;
        }
    }

    PSMTXTrans(tmpMtx, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, tmpMtx);

    for (; i < 3; i++) {
        s32 d = S32(w, 0x78 + i * 4);
        func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
        func_8005f82c(S32(w, 0x44 + i * 4), tmpMtx, (f32)(S32(w, 0x50) - 1));
    }

    func_8005fc48(0, 0.0f, 0.0f);
    func_8005f82c(S32(w, 0x18), tmpMtx, (f32)(S32(w, 0x1c) - 1));

    if (S32(w, 0x84) == 1 && S32(w, 0x14) != 0) {
        func_8005f82c(S32(w, 0x10), tmpMtx, (f32)(S32(w, 0x14) - 1));
    }
    if (S32(w, 0x84) == 1 && S32(w, 0x58) != 0) {
        func_8005f82c(S32(w, 0x54), tmpMtx, (f32)(S32(w, 0x58) - 1));
    }
}
