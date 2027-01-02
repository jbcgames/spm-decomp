#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

void effDelete(u8 *eff);
f32 frand(f32 max);
void func_80061eb8(u8 *arg0, s32 arg1, f32 *x, f32 *y, f32 *z, Vec *v, f32 *a, f32 *b, s32 arg8, f32 *c, f32 *d, f32 r1, f32 r2);
u8 *camGetPtr(s32 id);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);
f32 dispCalcZ(Vec *v);
void dispEntry(s32 camId, s32 renderMode, f32 z, void (*cb)(s32, void *), void *param);
void func_800a9514(s32 camId, void *param);

void func_800a9224(u8 *eff);

void func_800a9224(u8 *eff) {
    u8 *work = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0x0) & 4) {
        *(u16 *)(eff + 0x0) &= ~4;
        effDelete(eff);
        return;
    }

    *(s32 *)(work + 0x20) += 1;
    f32 r2 = frand(1.4f);
    f32 r1 = frand(1.4f) - 0.7f;

    f32 dummy1, dummy2, dummy3, dummy4;
    f32 tx, ty, tz;
    Vec ofs;
    func_80061eb8(work + 0x28, 1, &tx, &ty, &tz, &ofs, &dummy3, &dummy4, 0, &dummy1, &dummy2, r1, r2);
    ofs.z += 10.0f;

    u8 *cam = camGetPtr(5);
    Mtx mtx;
    PSMTXRotRad(mtx, 'y', 0.017453292f * -*(f32 *)(cam + 0x180));
    PSMTXMultVec(mtx, &ofs, &ofs);

    tx += ofs.x;
    ty += ofs.y;
    tz += ofs.z;

    if (*(f32 *)(work + 0x4) > tx) {
        *(f32 *)(work + 0x10) -= 0.2f;
        if (*(f32 *)(work + 0x10) < -*(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x10) = -*(f32 *)(work + 0x1c);
        }
    } else {
        *(f32 *)(work + 0x10) += 0.2f;
        if (*(f32 *)(work + 0x10) > *(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x10) = *(f32 *)(work + 0x1c);
        }
    }

    if (*(f32 *)(work + 0x8) > ty) {
        *(f32 *)(work + 0x14) -= 0.2f;
        if (*(f32 *)(work + 0x14) < -*(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x14) = -*(f32 *)(work + 0x1c);
        }
    } else {
        *(f32 *)(work + 0x14) += 0.2f;
        if (*(f32 *)(work + 0x14) > *(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x14) = *(f32 *)(work + 0x1c);
        }
    }

    if (*(f32 *)(work + 0xc) > tz) {
        *(f32 *)(work + 0x18) -= 0.2f;
        if (*(f32 *)(work + 0x18) < -*(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x18) = -*(f32 *)(work + 0x1c);
        }
    } else {
        *(f32 *)(work + 0x18) += 0.2f;
        if (*(f32 *)(work + 0x18) > *(f32 *)(work + 0x1c)) {
            *(f32 *)(work + 0x18) = *(f32 *)(work + 0x1c);
        }
    }

    *(f32 *)(work + 0x10) *= 0.98f;
    *(f32 *)(work + 0x14) *= 0.98f;
    *(f32 *)(work + 0x18) *= 0.98f;
    *(f32 *)(work + 0x4) += *(f32 *)(work + 0x10);
    *(f32 *)(work + 0x8) += *(f32 *)(work + 0x14);
    *(f32 *)(work + 0xc) += *(f32 *)(work + 0x18);

    *(f32 *)(work + 0x48) += (*(f32 *)(work + 0x44) - *(f32 *)(work + 0x48)) * 0.03f;
    if (*(f32 *)(work + 0x48) != 0.0f) {
        Vec pos;
        pos.x = *(f32 *)(work + 0x4);
        pos.y = *(f32 *)(work + 0x8);
        pos.z = *(f32 *)(work + 0xc);
        Vec zpos = pos;
        dispEntry(5, 13, dispCalcZ(&zpos), func_800a9514, eff);
    }
}

}
