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

extern f64 sin(f64);
extern f64 fabs(f64);
extern u8 *camGetPtr(s32);
extern u8 *npcGetWorkPtr(void);
extern f32 func_801c38b4(u8 *);
extern f32 func_801c38a4(u8 *);
extern f32 func_801c38c4(u8 *);

s32 func_8022ae60(u8 *evt);

s32 func_8022ae60(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    f32 dt = F32(npc, 0x444);
    f32 deg = 0.017453292f;
    f32 y0, y1, x0, x1;
    Vec vel;

    if (F32(npc, 0x2a8) < F32(npc, 0x2e8) - 40.0f) {
        if (F32(npc, 0x53c) < 0.0f) {
            F32(npc, 0x53c) *= -1.0f;
        }
    }
    if (F32(npc, 0x2a8) > 40.0f + F32(npc, 0x2e8)) {
        if (F32(npc, 0x53c) > 0.0f) {
            F32(npc, 0x53c) *= -1.0f;
        }
    }

    F32(npc, 0x540) += dt;
    F32(npc, 0x544) += dt;

    if (F32(npc, 0x544) >= 0.25f * F32(npc, 0x54c) && F32(npc, 0x544) - dt < 0.25f * F32(npc, 0x54c)) {
        F32(npc, 0x538) = 0.5f * (F32(npc, 0x2a4) - 90.0f);
    } else if (F32(npc, 0x544) >= 0.75f * F32(npc, 0x54c) && F32(npc, 0x544) - dt < 0.75f * F32(npc, 0x54c)) {
        F32(npc, 0x538) = 0.5f * (140.0f - F32(npc, 0x2a4));
    }

    y0 = F32(npc, 0x538) * (f32)sin((f64)(deg * (360.0f * (F32(npc, 0x544) - dt) / F32(npc, 0x54c))));
    y1 = F32(npc, 0x538) * (f32)sin((f64)(deg * (360.0f * F32(npc, 0x544) / F32(npc, 0x54c))));

    if (F32(npc, 0x540) >= 0.25f * F32(npc, 0x548) && F32(npc, 0x540) - dt < 0.25f * F32(npc, 0x548)) {
        F32(npc, 0x534) = 0.5f * (F32(npc, 0x2a0) - (F32(npc, 0x2e0) - 100.0f));
    } else if (F32(npc, 0x540) >= 0.75f * F32(npc, 0x548) && F32(npc, 0x540) - dt < 0.75f * F32(npc, 0x548)) {
        F32(npc, 0x534) = 0.5f * ((100.0f + F32(npc, 0x2e0)) - F32(npc, 0x2a0));
    }

    x0 = F32(npc, 0x534) * (f32)sin((f64)(deg * (360.0f * (F32(npc, 0x540) - dt) / F32(npc, 0x548))));
    x1 = F32(npc, 0x534) * (f32)sin((f64)(deg * (360.0f * F32(npc, 0x540) / F32(npc, 0x548))));

    vel.x = x1 - x0;
    vel.y = y1 - y0;
    vel.z = F32(npc, 0x53c) * dt;

    if (S32(camGetPtr(5), 0x158) == 1) {
        u8 *work = npcGetWorkPtr();
        u8 *other = PTR(work, 8);
        s32 i;
        for (i = 0; i < S32(work, 4); i++, other += 0x748) {
            u32 flags = U32(other, 8);
            if ((flags & 1) && !(flags & 0x80000000U) && other != npc) {
                if ((u32)(S32(other, 0x49c) - 0x13f) <= 3U) {
                    if (fabs((f64)(F32(other, 0x2a4) - F32(npc, 0x2a4))) <= (f64)(50.0f + func_801c38b4(npc)) &&
                        fabs((f64)(F32(other, 0x2a0) - F32(npc, 0x2a0))) <= (f64)(50.0f + func_801c38a4(npc)) &&
                        fabs((f64)(F32(other, 0x2a8) - F32(npc, 0x2a8))) <= (f64)func_801c38c4(npc)) {
                        if ((F32(npc, 0x2a8) > F32(other, 0x2a8) && vel.z < 0.0f) ||
                            (F32(npc, 0x2a8) < F32(other, 0x2a8) && vel.z > 0.0f)) {
                            vel.z = 0.0f;
                            break;
                        }
                        if (fabs((f64)(F32(npc, 0x2a8) - F32(other, 0x2a8))) < 5.0 &&
                            S32(npc, 0) < S32(other, 0)) {
                            vel.z = 0.0f;
                        }
                    }
                }
            }
        }
    }

    F32(npc, 0x3f0) += vel.x;
    F32(npc, 0x3f4) += vel.y;
    F32(npc, 0x3f8) += vel.z;

    if (F32(npc, 0x540) >= F32(npc, 0x548)) {
        F32(npc, 0x540) -= F32(npc, 0x548);
    }
    if (F32(npc, 0x544) >= F32(npc, 0x54c)) {
        F32(npc, 0x544) -= F32(npc, 0x54c);
    }

    return 2;
}
