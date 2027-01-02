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

typedef struct HitQuery {
    u32 unk0[3];
    Vec pos;
    Vec dir;
    Vec hitPos;
    Vec hitNorm;
    f32 dist;
    void *user;
} HitQuery;

extern void *hitCheckVecFilter(HitQuery *, void *);
extern s32 func_80218af8(void *, void *);
extern f64 fabs(f64);

void *func_802183dc(u8 *npc, Vec *vel);

void *func_802183dc(u8 *npc, Vec *vel) {
    u8 *w = PTR(npc, 0x510);
    f32 mag = PSVECMag(vel);
    Vec dir;
    Vec p0, p1, p2;
    Vec probes[3];
    f32 halfExt;
    s32 axis;
    f32 ax, ay, az;
    void *bestHit = NULL;
    f32 minDist;
    s32 i;

    if (mag == 0.0f) {
        return NULL;
    }

    PSVECNormalize(vel, &dir);
    ax = (f32)fabs((f64)dir.x);
    ay = (f32)fabs((f64)dir.y);
    az = (f32)fabs((f64)dir.z);

    if (ax >= ay && ax >= az) {
        axis = 0;
        halfExt = F32(w, 0x14);
        p0.x = F32(npc, 0x2a0);
        p0.y = F32(npc, 0x2a4) + F32(w, 0x18);
        p0.z = F32(npc, 0x2a8);
        p1.x = F32(npc, 0x2a0);
        p1.y = F32(npc, 0x2a4);
        p1.z = F32(npc, 0x2a8);
        p2.x = F32(npc, 0x2a0);
        p2.y = F32(npc, 0x2a4) - F32(w, 0x18);
        p2.z = F32(npc, 0x2a8);
    } else if (ay >= ax && ay >= az) {
        axis = 1;
        halfExt = F32(w, 0x18);
        p0.x = F32(npc, 0x2a0) + F32(w, 0x14);
        p0.y = F32(npc, 0x2a4);
        p0.z = F32(npc, 0x2a8);
        p1.x = F32(npc, 0x2a0);
        p1.y = F32(npc, 0x2a4);
        p1.z = F32(npc, 0x2a8);
        p2.x = F32(npc, 0x2a0) - F32(w, 0x14);
        p2.y = F32(npc, 0x2a4);
        p2.z = F32(npc, 0x2a8);
    } else {
        axis = 2;
        halfExt = F32(w, 0x1c);
        p0.x = F32(npc, 0x2a0);
        p0.y = F32(npc, 0x2a4) + F32(w, 0x18);
        p0.z = F32(npc, 0x2a8);
        p1.x = F32(npc, 0x2a0);
        p1.y = F32(npc, 0x2a4);
        p1.z = F32(npc, 0x2a8);
        p2.x = F32(npc, 0x2a0);
        p2.y = F32(npc, 0x2a4) - F32(w, 0x18);
        p2.z = F32(npc, 0x2a8);
    }

    probes[0] = p2;
    probes[1] = p1;
    probes[2] = p0;
    minDist = mag + halfExt;

    for (i = 0; i < 3; i++) {
        HitQuery hit;
        void *res;
        hit.pos = probes[i];
        hit.dir = dir;
        hit.dist = mag + halfExt;
        hit.user = npc;
        res = hitCheckVecFilter(&hit, (void *)func_80218af8);
        if (res != NULL && hit.dist < minDist) {
            minDist = hit.dist;
            bestHit = res;
            if (axis == 0) {
                F32(npc, 0x2a0) = hit.hitPos.x - dir.x * halfExt;
            } else if (axis == 1) {
                F32(npc, 0x2a4) = hit.hitPos.y - dir.y * halfExt;
            } else {
                F32(npc, 0x2a8) = hit.hitPos.z - dir.z * halfExt;
            }
        }
    }

    if (bestHit == NULL) {
        PSVECAdd((Vec *)(npc + 0x2a0), vel, (Vec *)(npc + 0x2a0));
    }

    return bestHit;
}
