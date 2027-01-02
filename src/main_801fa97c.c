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

extern f32 func_801c3968(u8 *, s32);
extern f32 func_801c3930(u8 *, s32);
extern f64 fabs(f64);
extern f64 sqrt(f64);

void func_801fa97c(u8 *part);

void func_801fa97c(u8 *part) {
    u8 *npc = PTR(part, 0x388);
    u8 *prev = PTR(part, 0x38c);
    s32 id = (s32)U16(part, 0);
    f32 step;
    f32 dy;
    f32 h;
    f32 dx, dz, dist, limit;

    if (PTR(npc, 0x510) == NULL) {
        return;
    }

    step = F32(npc, 0x3b8) * F32(npc, 0x444);
    if (step <= 0.001f) {
        return;
    }

    dy = F32(prev, 0xc) - F32(part, 0xc);
    h = 0.5f * func_801c3968(npc, id);
    if (fabs((f64)dy) > (f64)h) {
        if (dy > 0.0f) {
            F32(part, 0xc) = F32(prev, 0xc) - 0.5f * func_801c3968(PTR(part, 0x388), id);
        } else {
            F32(part, 0xc) = F32(prev, 0xc) + 0.5f * func_801c3968(PTR(part, 0x388), id);
        }
    } else if (fabs((f64)dy) < (f64)step) {
        F32(part, 0xc) = F32(prev, 0xc);
    } else {
        if (dy > 0.0f) {
            F32(part, 0xc) += step;
        } else {
            F32(part, 0xc) -= step;
        }
    }

    dx = F32(prev, 8) - F32(part, 8);
    dz = F32(prev, 0x10) - F32(part, 0x10);
    dist = (f32)sqrt((f64)(dx * dx + dz * dz));
    limit = 0.5f * (func_801c3930(PTR(prev, 0x388), id) + func_801c3930(PTR(part, 0x388), id));

    while (dist > limit) {
        if ((s32)F32(part, 8) == S32(part, 0x2ac)) {
            S32(part, 0x2a8) = 1;
        } else if ((s32)F32(part, 0x10) == S32(part, 0x2b0)) {
            S32(part, 0x2a8) = 0;
        }

        if (S32(part, 0x2a8) == 0) {
            f32 diff = (f32)S32(part, 0x2ac) - F32(part, 8);
            if (fabs((f64)diff) <= (f64)step) {
                F32(part, 8) = (f32)S32(part, 0x2ac);
            } else if (diff > 0.0f) {
                F32(part, 8) += step;
            } else {
                F32(part, 8) -= step;
            }
        } else {
            f32 diff = (f32)S32(part, 0x2b0) - F32(part, 0x10);
            if (fabs((f64)diff) <= (f64)step) {
                F32(part, 0x10) = (f32)S32(part, 0x2b0);
            } else if (diff > 0.0f) {
                F32(part, 0x10) += step;
            } else {
                F32(part, 0x10) -= step;
            }
        }

        if ((s32)F32(part, 8) == S32(part, 0x2ac) && (s32)F32(part, 0x10) == S32(part, 0x2b0)) {
            S32(part, 0x2ac) = (s32)F32(prev, 8);
            S32(part, 0x2b0) = (s32)F32(prev, 0x10);
            if ((s32)(f32)fabs((f64)(F32(prev, 0x10) - F32(part, 0x10))) == 0) {
                S32(part, 0x2a8) = 0;
            } else if ((s32)(f32)fabs((f64)(F32(prev, 8) - F32(part, 8))) == 0) {
                S32(part, 0x2a8) = 1;
            }
        }

        dx = F32(prev, 8) - F32(part, 8);
        dz = F32(prev, 0x10) - F32(part, 0x10);
        dist = (f32)sqrt((f64)(dx * dx + dz * dz));
    }

    F32(part, 0xc8) = (S32(part, 0x2a8) == 0) ? 0.0f : 270.0f;
}
