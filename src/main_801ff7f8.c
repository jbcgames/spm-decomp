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
extern f32 angleABf(f32, f32, f32, f32);
extern f64 fabs(f64);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_801ff7f8(u8 *evt, s32 isFirst);

s32 func_801ff7f8(u8 *evt, s32 isFirst) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    f32 dt = F32(npc, 0x444);
    f32 deg = 0.017453292f;
    f32 dx;
    f32 dirAng;

    if ((U32(npc, 0x430) | U32(npc, 0x434)) == 0) {
        return 0;
    }

    angleABf(F32(npc, 0x2a0), F32(npc, 0x2a8), F32(mario, 0x5c), F32(mario, 0x64));

    if (isFirst) {
        S32(evt, 0x74) = 0;
        F32(npc, 0x42c) = 0.0f;
        F32(npc, 0x428) = 0.0f;
        F32(npc, 0x41c) = 0.0f;
        F32(npc, 0x418) = 0.0f;
        F32(npc, 0x494) = 0.0f;
        F32(npc, 0x3b8) = 0.0f;
        F32(npc, 0x45c) = 0.0f;
        F32(npc, 0x44c) = 0.0f;
        S32(npc, 0x510) = 0;
        S32(npc, 0x508) = (F32(npc, 0x2a0) < F32(mario, 0x5c)) ? 1 : -1;
    }

    dx = (f32)fabs((f64)(F32(npc, 0x2a0) - F32(mario, 0x5c)));
    dirAng = (F32(npc, 0x2a0) < F32(mario, 0x5c)) ? 90.0f : 270.0f;

    switch (S32(npc, 0x510)) {
        case 0:
            if (dx > 120.0f) {
                F32(npc, 0x45c) = 1.5f;
                F32(npc, 0x44c) = (S32(evt, 0x74) == 0) ? 1.5f : 0.0f;
                S32(evt, 0x74) = 1;
            } else {
                S32(npc, 0x510) = 5;
            }
            break;
        case 1:
            F32(npc, 0x42c) = 0.0f;
            F32(npc, 0x428) = 0.0f;
            F32(npc, 0x440) = 0.0f;
            F32(npc, 0x45c) = 0.0f;
            F32(npc, 0x44c) = 0.0f;
            U32(npc, 8) &= ~0x20000000U;
            S32(npc, 0x510) = 2;
            /* fallthrough */
        case 2: {
            f32 t = F32(npc, 0x440);
            f32 pt = t - dt;
            f32 spd = 200.0f * (t * t - pt * pt) / dt;
            if (spd > 200.0f) {
                spd = 200.0f;
            }
            F32(npc, 0x3b8) = spd;
            F32(npc, 0x3b4) = dirAng;
            S32(npc, 0x508) = (F32(npc, 0x2a0) < F32(mario, 0x5c)) ? 1 : -1;
            if (dx < 120.0f) {
                S32(npc, 0x510) = 3;
            }
            break;
        }
        case 3:
            F32(npc, 0x42c) = 0.0f;
            F32(npc, 0x428) = 0.0f;
            F32(npc, 0x440) = 0.0f;
            F32(npc, 0x3b4) = dirAng;
            S32(npc, 0x510) = 4;
            /* fallthrough */
        case 4:
            F32(npc, 0x3b8) -= 200.0f * dt;
            if (F32(npc, 0x3b8) > 0.0f) {
                break;
            }
            F32(npc, 0x3b8) = 0.0f;
            S32(npc, 0x510) = 5;
            /* fallthrough */
        case 5:
            F32(npc, 0x42c) = 0.0f;
            F32(npc, 0x428) = 0.0f;
            F32(npc, 0x440) = 0.0f;
            U32(npc, 8) |= 0x20000000U;
            S32(npc, 0x510) = 6;
            /* fallthrough */
        case 6: {
            f32 t = F32(npc, 0x440);
            f32 pt = t - dt;
            S32(npc, 0x508) = (F32(npc, 0x2a0) < F32(mario, 0x5c)) ? 1 : -1;
            F32(npc, 0x3b8) = 80.0f * ((f32)sin((f64)(1.5707964f * t - 1.5707964f)) - (f32)sin((f64)(1.5707964f * pt - 1.5707964f))) / dt;
            if (dx > 120.0f && F32(npc, 0x45c) == 0.0f) {
                F32(npc, 0x45c) = 1.5f;
                F32(npc, 0x44c) = 0.5f;
            }
            break;
        }
    }

    if (1.5f <= F32(npc, 0x44c)) {
        S32(npc, 0x510) = 1;
    }

    F32(npc, 0x3f0) = F32(npc, 0x3b8) * dt * (f32)sin((f64)(deg * F32(npc, 0x3b4)));
    F32(npc, 0x3f4) = 0.0f;
    F32(npc, 0x3f8) = F32(npc, 0x3b8) * dt * -(f32)cos((f64)(deg * F32(npc, 0x3b4)));
    return 0;
}
