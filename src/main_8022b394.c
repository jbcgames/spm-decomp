#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define U32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define U8(p, off)  (*(u8  *)((u8 *)(p) + (off)))
#define S8(p, off)  (*(s8  *)((u8 *)(p) + (off)))
#define PTR(p, off) (*(u8 **)((u8 *)(p) + (off)))

extern f64 sin(f64);
extern f64 cos(f64);
extern f64 tan(f64);
extern f64 atan2(f64, f64);
extern f64 sqrt(f64);
extern f64 fabs(f64);
extern f64 floor(f64);
extern f64 fmod(f64, f64);
extern f32 sinf(f32);
extern f32 cosf(f32);


extern u8 *camGetPtr(s32 camId);
extern u8 *npcGetWorkPtr(void);

s32 func_8022b394(u8 *evt);
s32 func_8022b394(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    f32 y0, y1, x0, x1;
    Vec delta;

    if (F32(npc, 0x2a8) < F32(npc, 0x2e8) - 40.0f && F32(npc, 0x53c) < 0.0f) {
        F32(npc, 0x53c) = -1.0f * F32(npc, 0x53c);
    }
    if (F32(npc, 0x2a8) > F32(npc, 0x2e8) + 40.0f && F32(npc, 0x53c) > 0.0f) {
        F32(npc, 0x53c) = -1.0f * F32(npc, 0x53c);
    }

    F32(npc, 0x540) += F32(npc, 0x444);
    F32(npc, 0x544) += F32(npc, 0x444);

    if (F32(npc, 0x544) >= 0.25f * F32(npc, 0x54c) &&
        F32(npc, 0x544) - F32(npc, 0x444) < 0.25f * F32(npc, 0x54c)) {
        F32(npc, 0x538) = F32(npc, 0x2a4) - 90.0f;
    } else if (F32(npc, 0x544) >= 0.75f * F32(npc, 0x54c) &&
               F32(npc, 0x544) - F32(npc, 0x444) < 0.75f * F32(npc, 0x54c)) {
        F32(npc, 0x538) = 0.5f * (140.0f - F32(npc, 0x2a4));
    }

    y0 = F32(npc, 0x538) * (f32)sin(0.017453292f * (360.0f * (F32(npc, 0x544) - F32(npc, 0x444)) / F32(npc, 0x54c)));
    y1 = F32(npc, 0x538) * (f32)sin(0.017453292f * (360.0f * F32(npc, 0x544) / F32(npc, 0x54c)));

    if (F32(npc, 0x540) >= 0.25f * F32(npc, 0x548) &&
        F32(npc, 0x540) - F32(npc, 0x444) < 0.25f * F32(npc, 0x548)) {
        F32(npc, 0x534) = 0.5f * (F32(npc, 0x2a0) - (F32(npc, 0x2e0) - 75.0f));
    } else if (F32(npc, 0x540) >= 0.75f * F32(npc, 0x548) &&
               F32(npc, 0x540) - F32(npc, 0x444) < 0.75f * F32(npc, 0x548)) {
        F32(npc, 0x534) = 0.5f * (0.5f * ((F32(npc, 0x2e0) + 75.0f) - F32(npc, 0x2a0)));
    }

    x0 = F32(npc, 0x534) * (f32)sin(0.017453292f * (360.0f * (F32(npc, 0x540) - F32(npc, 0x444)) / F32(npc, 0x548)));
    x1 = F32(npc, 0x534) * (f32)sin(0.017453292f * (360.0f * F32(npc, 0x540) / F32(npc, 0x548)));

    delta.x = x1 - x0;
    delta.y = y1 - y0;
    delta.z = F32(npc, 0x53c) * F32(npc, 0x444);

    if (S32(camGetPtr(5), 0x158) == 1) {
        u8 *wp = npcGetWorkPtr();
        u8 *e = PTR(wp, 0x8);
        s32 i;
        for (i = 0; i < S32(wp, 0x4); i++, e += 0x748) {
            if ((U32(e, 0x8) & 1) != 0 && (U32(e, 0x8) & 0x80000000) == 0 && S32(e, 0x510) == 0) {
                switch (S32(e, 0x49c)) {
                    case 0x13f:
                        F32(e, 0x2a8) = 20.0f;
                        break;
                    case 0x140:
                        F32(e, 0x2a8) = -20.0f;
                        break;
                    case 0x141:
                        F32(e, 0x2a8) = -30.0f;
                        break;
                    case 0x142:
                        F32(e, 0x2a8) = -40.0f;
                        break;
                }
            }
        }
    }

    F32(npc, 0x3f0) += delta.x;
    F32(npc, 0x3f4) += delta.y;
    F32(npc, 0x3f8) += delta.z;

    if (F32(npc, 0x540) >= F32(npc, 0x548)) {
        F32(npc, 0x540) -= F32(npc, 0x548);
    }
    if (F32(npc, 0x544) >= F32(npc, 0x54c)) {
        F32(npc, 0x544) -= F32(npc, 0x54c);
    }
    return 2;
}
