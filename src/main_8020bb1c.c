#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern u8 *marioGetPtr(void);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern void func_801c8d54(u8 *);
extern u8 *func_800a765c(s32, f32, f32, f32);
extern void func_800a779c(u8 *, s32, u8 *);
extern void spsndSFXOn_3D(const char *, Vec *);
extern void func_800987a4(s32, f32, f32, f32, f32);
extern f64 fabs(f64);

s32 func_8020bb1c(u8 *evt, s32 isFirst);

s32 func_8020bb1c(u8 *evt, s32 isFirst) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    f32 dt = F32(npc, 0x444);
    f32 prevT;
    f32 t;
    f32 t2;
    s32 passed;

    if (isFirst) {
        S32(evt, 0x78) = 300;
        F32(evt, 0x74) = 0.0f;
        F32(evt, 0x7c) = 0.0f;
        F32(evt, 0x80) = 0.0f;
        F32(evt, 0x84) = 0.0f;
        F32(evt, 0x88) = 0.0f;
        F32(evt, 0x8c) = F32(npc, 0x2a4);
    }

    prevT = F32(evt, 0x7c);
    t = prevT + dt;
    F32(evt, 0x7c) = t;

    if (PTR(npc, 0x514) != NULL) {
        F32(evt, 0x88) += dt;
    }

    if (PTR(npc, 0x514) == NULL) {
        if (t < 0.8f) {
            F32(evt, 0x74) = intplGetValue(5, (s32)(128.0f * t), 102, 450.0f, 50.0f);
        } else {
            F32(evt, 0x74) = 50.0f;
        }
    } else {
        t2 = F32(evt, 0x88);
        if (t < 0.8f) {
            F32(evt, 0x74) = intplGetValue(5, (s32)(128.0f * t), 102, 450.0f, 50.0f);
        } else if (t2 < 0.5f) {
            F32(evt, 0x74) = intplGetValue(2, (s32)(128.0f * t2), 64, 50.0f, (f32)S32(evt, 0x78));
        } else {
            F32(evt, 0x74) = (f32)S32(evt, 0x78);
        }
    }

    passed = 0;
    if (F32(mario, 0x5c) >= F32(npc, 0x2a0)) {
        if (S32(npc, 0x508) < 0) {
            passed = 1;
        }
    } else {
        if (S32(npc, 0x508) > 0) {
            passed = 1;
        }
    }

    if (t > 1.0f && prevT <= 1.0f) {
        U32(npc, 8) |= 8;
        func_801c8d54(npc);
    }

    if (S32(npc, 0x51c) >= 0) {
        F32(npc, 0x3f0) += F32(evt, 0x74) * dt;
    } else {
        F32(npc, 0x3f0) -= F32(evt, 0x74) * dt;
    }

    if (PTR(npc, 0x514) == NULL && t > 1.0f) {
        f32 tgt = (2.0f * F32(mario, 0x60) + F32(evt, 0x8c)) / 3.0f;
        if (fabs((f64)(F32(npc, 0x2a4) - tgt)) <= 30.0 || F32(npc, 0x2a4) <= tgt) {
            u8 *e = func_800a765c(1, F32(npc, 0x2a0), F32(npc, 0x2a4), F32(npc, 0x2a8));
            func_800a779c(e, -1, npc + 0x24);
            PTR(npc, 0x514) = e;
            U32(npc, 8) &= ~8U;
            func_801c8d54(npc);
        }
    }

    if (PTR(npc, 0x514) != NULL) {
        f32 vz;
        f32 vy;
        f32 maxStep = 50.0f * dt;
        if (passed) {
            vz = F32(evt, 0x84);
        } else {
            vz = (F32(mario, 0x64) >= F32(npc, 0x2a8)) ? maxStep : -maxStep;
            F32(evt, 0x84) = vz;
        }
        F32(npc, 0x3f8) += vz;

        if (passed) {
            vy = F32(evt, 0x80);
        } else {
            f32 dy = F32(mario, 0x60) - F32(npc, 0x2a4);
            if (dy > maxStep) {
                vy = maxStep;
            } else if (dy < -maxStep) {
                vy = -maxStep;
            } else {
                vy = dy;
            }
            F32(evt, 0x80) = vy;
        }
        F32(npc, 0x3f4) += vy;
    }

    if (U32(npc, 0x408) != 0) {
        spsndSFXOn_3D("SFX_BS_LRB_MISILE_BOMB1", (Vec *)(npc + 0x2a0));
        func_800987a4(2, F32(npc, 0x2a0), F32(npc, 0x2a4), F32(npc, 0x2a8), 1.0f);
        return 2;
    }

    return 0;
}
