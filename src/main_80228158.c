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

extern u8 *lbl_805aea10;
extern u8 *npcIdToPtr(s32);
extern u8 *npcGetPartById(u8 *, s32);

void func_80228158(void);

void func_80228158(void) {
    s32 i, j;

    for (i = 0; i < 4; i++) {
        s32 isZero = (i == 0);
        u8 *other = isZero ? PTR(lbl_805aea10, 0x20) : npcIdToPtr(0x10000000 | (i + 9));
        u8 *boss;
        u8 *p0;
        u8 *p1;
        f32 seg;
        Vec *pts;

        if (U16(lbl_805aea10, 0) & (1 << i)) {
            continue;
        }
        boss = PTR(lbl_805aea10, 0x20);
        if (boss == NULL || other == NULL) {
            continue;
        }
        p0 = npcGetPartById(boss, 1);
        p1 = npcGetPartById(other, isZero ? 2 : 1);
        if (p0 == NULL || p1 == NULL) {
            continue;
        }
        if (i > 0 && (U16(lbl_805aea10, 0) & 0x10) && S32(other, 0x510) == 2) {
            continue;
        }

        seg = PSVECDistance((Vec *)(p0 + 8), (Vec *)(p1 + 8)) / 10.0f;
        if (seg < 15.0f) {
            seg = 15.0f;
        }

        pts = (Vec *)(lbl_805aea10 + i * 0x78 + 0x104);
        pts[0] = *(Vec *)(p0 + 8);
        pts[9] = *(Vec *)(p1 + 8);

        for (j = 0; j < 8; j++) {
            f32 d, t;
            pts[j + 1].y -= 1.0f;
            d = PSVECDistance(&pts[j], &pts[j + 1]);
            t = 1.0f - seg / d;
            pts[j + 1].x += t * (pts[j].x - pts[j + 1].x);
            pts[j + 1].y += t * (pts[j].y - pts[j + 1].y);
            pts[j + 1].z += t * (pts[j].z - pts[j + 1].z);
            if (pts[j + 1].y < 5.0f) {
                pts[j + 1].y = 5.0f;
            }
        }

        for (j = 9; j > 0; j--) {
            f32 d, t;
            pts[j - 1].y -= 1.0f;
            d = PSVECDistance(&pts[j], &pts[j - 1]);
            t = 1.0f - seg / d;
            pts[j - 1].x += t * (pts[j].x - pts[j - 1].x);
            pts[j - 1].y += t * (pts[j].y - pts[j - 1].y);
            pts[j - 1].z += t * (pts[j].z - pts[j - 1].z);
            if (pts[j - 1].y < 5.0f) {
                pts[j - 1].y = 5.0f;
            }
        }

        if (i > 0 && S32(other, 0x510) == 1) {
            for (j = 1; j < 9; j++) {
                Vec tmp;
                f32 f = (f32)j / 9.0f;
                tmp.x = F32(p0, 8) * (1.0f - f) + F32(p1, 8) * f;
                tmp.y = F32(p0, 0xc) * (1.0f - f) + F32(p1, 0xc) * f;
                tmp.z = F32(p0, 0x10) * (1.0f - f) + F32(p1, 0x10) * f;
                PSVECDistance(&tmp, &pts[j]);
                pts[j].x += 1.0f * (tmp.x - pts[j].x);
                pts[j].y += 1.0f * (tmp.y - pts[j].y);
                pts[j].z += 1.0f * (tmp.z - pts[j].z);
                if (pts[j].y < 5.0f) {
                    pts[j].y = 5.0f;
                }
            }
        }
    }

    for (j = 0; j < 10; j++) {
        u8 *p = npcGetPartById(PTR(lbl_805aea10, 0x20), j + 4);
        if (p != NULL) {
            *(Vec *)(p + 8) = ((Vec *)(lbl_805aea10 + 0x104))[j];
        }
    }
}
