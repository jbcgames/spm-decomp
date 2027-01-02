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

extern f32 evtGetFloat(u8 *, s32);
extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *, s32);
extern void func_801b4fcc(u8 *, Vec *);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 compAngle(f32, f32);
extern f32 distABf(f32, f32, f32, f32);
extern void func_8014b518(Vec *, f32);
extern f32 marioGetDashSpeedRaw(s32);
extern s32 func_80131054(s32);
extern u8 *func_80131124(s32);
extern void func_8016436c(u8 *, Vec *, f32);
extern f64 fabs(f64);

s32 func_8020b350(u8 *evt);

s32 func_8020b350(u8 *evt) {
    f32 scale = evtGetFloat(evt, *(s32 *)PTR(evt, 0x14));
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    Vec pos, src, dir, diff, d2;
    f32 a1, a2, dist, k, f, spd;
    s32 idx;

    func_801b4fcc(npcGetPartById(npc, 3), &pos);
    src = pos;
    src.x += 30.0f * (f32)S32(npc, 0x508);
    PSVECSubtract(&src, (Vec *)(mario + 0x5c), &dir);
    diff = dir;
    PSVECNormalize(&dir, &dir);
    dir.y *= 3.0f;
    PSVECNormalize(&dir, &dir);

    a1 = angleABf(pos.x - 15.0f * (f32)S32(npc, 0x508), pos.y, F32(mario, 0x5c), 20.0f + F32(mario, 0x60));
    a2 = angleABf(0.0f, 0.0f, (f32)S32(npc, 0x508), 0.0f);
    PSVECSubtract(&pos, (Vec *)(mario + 0x5c), &d2);
    if (fabs((f64)compAngle(a1, a2)) > 55.0 && PSVECMag(&d2) > 50.0f) {
        func_8014b518(&dir, 0.0f);
        return 2;
    }

    dist = distABf(0.0f, 0.0f, diff.x, diff.y);
    if (dist >= 800.0f) {
        k = 0.0f;
    } else if (dist <= 96.0f) {
        k = 1.0f;
    } else {
        k = (800.0f - dist) / 704.0f;
    }
    f = 0.9f * (0.01f * (250.0f * k * scale));
    spd = marioGetDashSpeedRaw((s8)U8(mario, 0x38)) - (marioGetDashSpeedRaw(0) - f);
    if (spd < 0.0f) {
        spd = 0.0f;
    }
    func_8014b518(&dir, spd);

    idx = func_80131054(0);
    if (idx >= 0) {
        u8 *obj = func_80131124(idx);
        if (obj != NULL) {
            func_801b4fcc(npcGetPartById(npc, 3), &pos);
            src = pos;
            src.x += 30.0f * (f32)S32(npc, 0x508);
            PSVECSubtract(&src, (Vec *)(obj + 0x34), &dir);
            diff = dir;
            PSVECNormalize(&dir, &dir);
            dir.y *= 3.0f;
            PSVECNormalize(&dir, &dir);

            a1 = angleABf(pos.x - 15.0f * (f32)S32(npc, 0x508), pos.y, F32(obj, 0x34), 10.0f + F32(obj, 0x38));
            a2 = angleABf(0.0f, 0.0f, (f32)S32(npc, 0x508), 0.0f);
            PSVECSubtract(&pos, (Vec *)(obj + 0x34), &d2);
            if (fabs((f64)compAngle(a1, a2)) > 70.0 && PSVECMag(&d2) > 50.0f) {
                func_8016436c(obj, &dir, 0.0f);
            } else {
                dist = distABf(0.0f, 0.0f, diff.x, diff.y);
                if (dist >= 800.0f) {
                    k = 0.0f;
                } else if (dist <= 96.0f) {
                    k = 1.0f;
                } else {
                    k = (800.0f - dist) / 704.0f;
                }
                func_8016436c(obj, &dir, 0.9f * (0.01f * (275.0f * k * scale)));
            }
        }
    }

    return 2;
}
