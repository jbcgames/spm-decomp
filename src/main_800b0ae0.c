#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

extern u8 *gp;

u8 *marioGetPtr(void);
void mapGetBlend(u8 *);
s32 hitCheckFilter(s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32);
void PSVECNormalize(Vec *, Vec *);
f64 sqrt(f64);
void effDelete(u8 *);
f32 dispCalcZ(Vec *);
void dispEntry(s32, s32, void (*)(s32, void *), void *, f32);
void func_800b0de8(s32, void *);

void func_800b0ae0(u8 *eff);

void func_800b0ae0(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    u8 *mp = marioGetPtr();
    f32 dt = *(f32 *)(gp + 0x1c);
    u8 blend[4];
    f32 dist, hx, hz, nx, ny, nz;
    Vec *dir;
    f32 len;

    mapGetBlend(blend);
    if (blend[3] == 0) {
        return;
    }

    if (*(u8 *)(w + 0x2c) != 0 && *(f32 *)(w + 0x20) < 0.0f) {
        dist = 64.0f;
        if (hitCheckFilter(0, &hx, &hx, &hz, &dist, &nx, &ny, &nz,
                           *(f32 *)(w + 0x1c) * dt + *(f32 *)(w + 4),
                           *(f32 *)(w + 0x20) * dt + *(f32 *)(w + 8),
                           *(f32 *)(w + 0x24) * dt + *(f32 *)(w + 0xc),
                           0.0f, -1.0f, 0.0f) != 0) {
            if (dist < 10.0f) {
                *(f32 *)(w + 0x20) = 0.7f * -*(f32 *)(w + 0x20);
                *(f32 *)(w + 0x1c) *= 0.9f;
                *(s32 *)(w + 0x28) += 1;
                *(u8 *)(w + 0x2c) = 0;
            }
        }
    }

    if (*(s32 *)(w + 0x28) != 0) {
        *(f32 *)(w + 0x20) += -0.1f * dt;
        if (*(f32 *)(w + 0x20) < -3.0f) {
            *(f32 *)(w + 0x20) = -3.0f;
        }
    }

    if (*(f32 *)(mp + 0x60) - *(f32 *)(w + 8) > 300.0f) {
        *(s32 *)(w + 0x38c) = -1;
    }

    ((Vec *)(w + 0x30))[*(s32 *)(w + 0x304)] = *(Vec *)(w + 4);
    dir = &((Vec *)(w + 0x198))[*(s32 *)(w + 0x304)];
    dir->x = *(f32 *)(w + 0x1c);
    dir->y = *(f32 *)(w + 0x20);
    dir->z = 0.0f;
    len = dir->z * dir->z + (dir->x * dir->x + dir->y * dir->y);
    if (len > 0.01f) {
        PSVECNormalize(dir, dir);
        len = (f32)sqrt((f64)len);
    } else if (*(s32 *)(w + 0x300) >= 1) {
        *dir = ((Vec *)(w + 0x198))[(*(s32 *)(w + 0x300) - 1) % *(s32 *)(w + 0x388)];
    }

    *(f32 *)(w + 0x384) += len;
    ((f32 *)(w + 0x30c))[*(s32 *)(w + 0x304)] = *(f32 *)(w + 0x384);
    *(s32 *)(w + 0x308) = *(s32 *)(w + 0x300) + 1;
    *(f32 *)(w + 0x384) = 0.0f;
    *(s32 *)(w + 0x300) += 1;
    *(s32 *)(w + 0x304) += 1;
    if (*(s32 *)(w + 0x304) >= *(s32 *)(w + 0x388)) {
        *(s32 *)(w + 0x304) = 0;
    }

    *(f32 *)(w + 4) += *(f32 *)(w + 0x1c) * dt;
    *(f32 *)(w + 8) += *(f32 *)(w + 0x20) * dt;
    *(f32 *)(w + 0xc) += *(f32 *)(w + 0x24) * dt;

    if (*(s32 *)(w + 0x38c) < 0) {
        effDelete(eff);
    } else {
        dispEntry(5, 10, func_800b0de8, eff, dispCalcZ((Vec *)(w + 4)));
    }
}

}
