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

extern u8 *npcGetPartById(u8 *, s32);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern f32 distABf(f32, f32, f32, f32);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_801d9f34(u8 *evt);

s32 func_801d9f34(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *p1 = npcGetPartById(npc, 1);
    f32 speed;
    f32 dt = F32(npc, 0x444);
    f32 deg = 0.017453292f;
    f32 dist;

    if (S32(npc, 0x530) == 0) {
        F32(npc, 0x45c) = 0.2f;
        F32(npc, 0x44c) = 0.0f;
        U32(p1, 0x30) |= 0x80000000U;
        F32(npc, 0x460) = 1.0f;
        F32(npc, 0x450) = 0.0f;
        F32(npc, 0x47c) = 0.0f;
        F32(npc, 0x480) = 0.0f;
        F32(npc, 0x484) = 0.0f;
        F32(npc, 0xe4) = 0.0f;
        F32(npc, 0xe8) = 0.0f;
        F32(npc, 0xec) = 1.0f;
        S32(npc, 0x530) = 100;
    } else if (S32(npc, 0x530) == 10) {
        F32(npc, 0x45c) = 0.5f;
        F32(npc, 0x44c) = 0.0f;
        U32(p1, 0x2c) |= 6U;
        S32(npc, 0x530) = 11;
    } else if (S32(npc, 0x530) == 11) {
        u8 a = (u8)intplGetValue(0, (s32)(1000.0f * F32(npc, 0x44c)), (s32)(1000.0f * F32(npc, 0x45c)), 255.0f, 0.0f);
        U8(npc, 0xff) = a;
        if (a == 0) {
            U32(npc, 8) |= 0x80000000U;
        }
        return 0;
    }

    speed = 100.0f;
    if (S32(npc, 0x37c) == 0x91) {
        speed = 125.0f;
    } else if (S32(npc, 0x37c) == 0x93) {
        speed = 150.0f;
    } else if (S32(npc, 0x37c) == 0x95) {
        speed = 175.0f;
    }

    F32(npc, 0x3b4) = F32(npc, 0x514);
    if (F32(npc, 0x45c) <= F32(npc, 0x44c)) {
        U32(p1, 0x30) &= ~0x80000000U;
    }

    if (S32(npc, 0x2ec) == 0) {
        f32 vx = speed * dt * (f32)sin((f64)(deg * F32(npc, 0x3b4)));
        f32 vy = speed * dt * -(f32)cos((f64)(deg * F32(npc, 0x3b4)));
        F32(npc, 0x3f0) = vx;
        F32(npc, 0x3f4) = vy;
        F32(npc, 0x3f8) = 0.0f;
        F32(npc, 0x47c) += vx;
        F32(npc, 0x480) += vy;
        dist = distABf(0.0f, 0.0f, F32(npc, 0x47c), F32(npc, 0x480));
    } else {
        f32 vy = speed * dt * (f32)cos((f64)(deg * F32(npc, 0x3b4)));
        f32 vz = speed * dt * (f32)sin((f64)(deg * F32(npc, 0x3b4)));
        F32(npc, 0x3f0) = 0.0f;
        F32(npc, 0x3f4) = vy;
        F32(npc, 0x3f8) = vz;
        F32(npc, 0x480) += vy;
        F32(npc, 0x484) += vz;
        dist = distABf(0.0f, 0.0f, F32(npc, 0x47c), F32(npc, 0x484));
    }

    if (dist <= 30.0f) {
        F32(npc, 0xe4) = intplGetValue(0, (s32)dist, 30, 0.0f, 0.2f);
        F32(npc, 0xe8) = intplGetValue(0, (s32)dist, 30, 0.0f, 0.5f);
    } else {
        s32 d = (dist >= 300.0f) ? 300 : (s32)dist;
        s32 t1 = (d > 250) ? (d - 250) : 0;
        s32 t2 = (d > 230) ? (d - 230) : 0;
        u8 alpha;
        F32(npc, 0xe4) = intplGetValue(0, t1, 50, 0.2f, 0.0f);
        F32(npc, 0xe8) = intplGetValue(0, d, 300, 0.5f, 1.0f);
        alpha = (u8)intplGetValue(0, t2, 70, 255.0f, 0.0f);
        U8(npc, 0xff) = alpha;
        if (alpha < 255) {
            U32(p1, 0x2c) |= 6U;
        }
    }

    if (dist >= 300.0f) {
        U32(npc, 8) |= 0x80000000U;
    }

    F32(p1, 0x3c) = 6.0f * (F32(npc, 0xe4) / 0.2f);
    F32(p1, 0x40) = 26.0f * F32(npc, 0xe8);
    F32(p1, 0x44) = 18.0f * F32(npc, 0xec);
    return 0;
}
