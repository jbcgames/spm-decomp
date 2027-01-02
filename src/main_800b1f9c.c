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

extern u8 *gp;
extern void effDelete(u8 *eff);
extern void *hitCheckFilter(void *filter, f32 *hx, f32 *hy, f32 *hz, f32 *dist, f32 *nx, f32 *ny, f32 *nz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
extern void func_800b24cc(f32 x, f32 y, f32 z, f32 scale);
extern f32 frand(f32 max);
extern s32 func_800611cc(void);
extern f32 dispCalcZ(Vec *pos);
extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void *param, f32 z);
extern void func_800b2394(s32 camId, void *param);

void func_800b1f9c(u8 *eff);
void func_800b1f9c(u8 *eff) {
    u8 *w = PTR(eff, 0xc);
    f32 dt = F32(gp, 0x1c);
    s32 alive = 0;
    s32 i;

    if ((U16(eff, 0x0) & 4) != 0) {
        U16(eff, 0x0) &= ~4;
        effDelete(eff);
        return;
    }

    if (F32(w, 0x2c) > F32(w, 0x30)) {
        effDelete(eff);
        return;
    }

    switch (S32(w, 0x0)) {
        case 0: {
            f32 nx = F32(w, 0x8) + F32(w, 0x1c) + F32(w, 0x24) * dt;
            f32 ny = F32(w, 0xc) + F32(w, 0x20) + F32(w, 0x28) * dt;
            f32 nz = F32(w, 0x10);
            f32 dist = 64.0f;
            f32 hxy, hz, n0, n1, n2;
            if (hitCheckFilter(NULL, &hxy, &hxy, &hz, &dist, &n0, &n1, &n2,
                               nx, ny, nz, 0.0f, -1.0f, 0.0f) != NULL && dist < 10.0f) {
                func_800b24cc(nx, ny, nz, F32(w, 0x14));
                S32(w, 0x0)++;
            }
            break;
        }
        case 1:
            F32(w, 0x220) = 100.0f;
            U8(w, 0x34) = 0;
            break;
    }

    F32(w, 0x1c) += F32(w, 0x24) * dt;
    F32(w, 0x20) += F32(w, 0x28) * dt;
    F32(w, 0x2c) += dt;
    F32(w, 0x220) -= dt;

    if (F32(w, 0x220) < 0.0f) {
        F32(w, 0x220) = 2.0f;
        for (i = 0; i < 30; i++) {
            u8 *p = w + i * 0x10;
            if (U8(p, 0x40) == 0) {
                U8(p, 0x40) = 1;
                F32(p, 0x4c) = 0.0f;
                F32(p, 0x44) = F32(w, 0x1c) + (frand(30.0f) - 15.0f) * 0.5f;
                F32(p, 0x48) = F32(w, 0x20) + (frand(30.0f) - 15.0f) * 0.5f;
                break;
            }
        }
    }

    for (i = 0; i < 30; i++) {
        u8 *p = w + i * 0x10;
        if (U8(p, 0x40) != 0) {
            if (F32(p, 0x4c) > F32(w, 0x3c)) {
                U8(p, 0x40) = 0;
            } else {
                F32(p, 0x4c) += dt;
                alive++;
            }
        }
    }

    if (U8(w, 0x34) != 0) {
        alive++;
    }

    if (alive == 0) {
        effDelete(eff);
        return;
    }

    if (func_800611cc() == 0) {
        Vec p1, p2;
        p1.x = F32(w, 0x8);
        p1.y = F32(w, 0xc);
        p1.z = F32(w, 0x10);
        p2 = p1;
        dispEntry(5, 0xd, func_800b2394, eff, dispCalcZ(&p2));
    }
}
