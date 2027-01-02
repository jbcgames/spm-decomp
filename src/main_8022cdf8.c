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

extern u8 lbl_804c7698[];
extern f32 reviseAngle(f32);
extern f64 sin(f64);
extern f64 cos(f64);
extern void animPoseDrawMtx(s32, Mtx, s32, f32, f32);

void func_8022cdf8(s32 camId, u8 *npc);

void func_8022cdf8(s32 camId, u8 *npc) {
    s32 i;
    f32 deg = 0.017453292f;
    (void)camId;

    if (npc == NULL || !(U32(npc, 8) & 1)) {
        return;
    }

    for (i = 0; i < 4; i++) {
        Vec pivot = { 0.0f, 0.0f, 0.0f };
        Vec off;
        u8 *entry = lbl_804c7698;
        f32 a1 = 0.0f;
        f32 a0 = 0.0f;
        f32 ang;
        Mtx m, mr, mt;

        switch (S32(npc, 0x510)) {
            case 2:
                pivot.x = 18.0f;
                pivot.y = 0.0f;
                pivot.z = 0.0f;
                entry = lbl_804c7698 + (i + 14) * 0x20;
                a1 = -405.0f;
                a0 = -315.0f;
                break;
            case 3:
                pivot.x = 18.0f;
                pivot.y = 0.0f;
                pivot.z = 0.0f;
                entry = lbl_804c7698 + (i + 10) * 0x20;
                a1 = -360.0f;
                a0 = 0.0f;
                break;
            case 4:
                pivot.x = 12.0f;
                pivot.y = 0.0f;
                pivot.z = 0.0f;
                entry = lbl_804c7698 + (i + 6) * 0x20;
                a1 = -405.0f;
                a0 = -315.0f;
                break;
        }

        if (S32(npc, 0x528) == 0) {
            f32 t = F32(npc, 0x52c);
            f32 s1, s2, c1, s3;
            ang = reviseAngle(a1 * t + (90.0f * (f32)i + a0));
            s1 = (f32)sin((f64)(deg * (90.0f * (f32)i + a0)));
            s2 = (f32)sin((f64)(deg * (180.0f * t)));
            off.x = F32(entry, 0) * (1.0f - t) + (100.0f * s2) * (-s1) - pivot.x * t;
            c1 = (f32)cos((f64)(deg * (90.0f * (f32)i + a0)));
            s3 = (f32)sin((f64)(deg * (180.0f * t)));
            off.y = F32(entry, 4) * (1.0f - t) + (100.0f * s3) * c1 + (-30.0f) * (1.0f - t) + t * (2.0f * pivot.x + pivot.y);
            off.z = pivot.z * t;
            pivot.x *= t;
        } else {
            ang = reviseAngle(90.0f * (f32)i + F32(npc, 0x524));
            off.x = -pivot.x;
            off.y = (2.0f * pivot.x + pivot.y) - 14.0f;
            off.z = pivot.z;
        }

        PSMTXIdentity(m);
        PSMTXTrans(mt, -pivot.x, -pivot.y, -pivot.z);
        PSMTXConcat(mt, m, m);
        PSMTXRotRad(mr, 'z', deg * ang);
        PSMTXConcat(mr, m, m);
        PSMTXTrans(mt, pivot.x, pivot.y, pivot.z);
        PSMTXRotRad(mr, 'y', deg * F32(npc, 0x3c4));
        PSMTXConcat(mr, m, m);
        PSMTXConcat(mt, m, m);
        PSMTXTrans(mt, F32(npc, 0x2a0), F32(npc, 0x2a4), F32(npc, 0x2a8));
        PSMTXConcat(mt, m, m);
        PSMTXTrans(mt, off.x, off.y, off.z);
        PSMTXConcat(mt, m, m);
        PSMTXTrans(mt, F32(npc, 0x9c), F32(npc, 0xa0), F32(npc, 0xa4));
        PSMTXConcat(mt, m, m);
        animPoseDrawMtx(S32(npc, 0x520), m, 2, 0.0f, 2.0f);
    }
}
