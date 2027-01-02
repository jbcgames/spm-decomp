#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

extern f32 lbl_805ae8a8;

void effDelete(u8 *);
void sincosf(f32, f32 *, f32 *);
f32 dispCalcZ(Vec *);
void dispEntry(s32, s32, void (*)(s32, void *), void *, f32);
void func_800a6e44(s32, void *);

void func_800a6b08(u8 *eff);

void func_800a6b08(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    s32 active = 0;
    s32 i;
    u8 *p;
    Vec mid;

    if (*(u16 *)eff & 4) {
        *(u16 *)eff &= ~4;
        *(u8 *)(w + 0x2c8) = 1;
    }

    {
        f32 tbl20[20] = {
            0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f,
            1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.3f, 0.2f, 0.1f
        };
        *(f32 *)(w + 0x34) = tbl20[*(s32 *)(w + 0x38)];
        if (++*(s32 *)(w + 0x38) >= 20) {
            *(s32 *)(w + 0x38) = 0;
        }
    }

    {
        f32 tbl4[4] = { 1.0f, 0.94f, 0.87f, 0.8f };
        *(f32 *)(w + 0x2c) = tbl4[*(s32 *)(w + 0x30)];
        if (++*(s32 *)(w + 0x30) >= 4) {
            *(s32 *)(w + 0x30) = 0;
        }
    }

    *(s32 *)(w + 0x24) += 1;
    p = w;
    for (i = 0; i < 64; i++, p += 0xa) {
        if (*(u8 *)(p + 0x48) == 0) {
            if (*(u8 *)(w + 0x28) == 0 || *(s32 *)(w + 0x40) < 3) {
                continue;
            }
            *(s32 *)(w + 0x40) = 0;
            *(s16 *)(p + 0x4c) = (s16)(8.0f * *(f32 *)(w + 0x18));
            *(s16 *)(p + 0x4e) = (s16)(8.0f * *(f32 *)(w + 0x1c));
            *(s16 *)(p + 0x50) = (s16)(8.0f * *(f32 *)(w + 0x20));
            *(u8 *)(p + 0x48) = 1;
            *(s16 *)(p + 0x4a) = 0;
        }
        if (*(s16 *)(p + 0x4a) > *(s32 *)(w + 0x44)) {
            *(u8 *)(p + 0x48) = 0;
        } else {
            *(s16 *)(p + 0x4a) += 1;
            active++;
        }
    }

    *(s32 *)(w + 0x40) += 1;
    if (*(u8 *)(w + 0x2c8) != 0) {
        *(u8 *)(w + 0x28) = 0;
        if (active == 0) {
            effDelete(eff);
            return;
        }
    }

    if (*(u8 *)(w + 0x2c9) != 0) {
        f32 s1, c1, s2, c2;
        u8 *w2;
        lbl_805ae8a8 += 3.0f;
        sincosf(lbl_805ae8a8, &s1, &c1);
        sincosf(0.345f * lbl_805ae8a8, &s2, &c2);
        w2 = *(u8 **)(eff + 0xc);
        *(f32 *)(w2 + 0x18) = 100.0f * s1 * c2 + *(f32 *)(w + 0xc);
        *(f32 *)(w2 + 0x1c) = 100.0f * s2 + *(f32 *)(w + 0x10);
        *(f32 *)(w2 + 0x20) = 100.0f * c1 * c2 + *(f32 *)(w + 0x14);
        if (*(s32 *)(w2 + 0) == 1) {
            *(f32 *)(w2 + 0x1c) += 2.0f;
        } else if (*(u8 *)(w2 + 0x2ca) == 0) {
            *(f32 *)(w2 + 0x1c) += 2.0f;
        }
    }

    mid.x = 0.5f * (*(f32 *)(w + 0xc) + *(f32 *)(w + 0x18));
    mid.y = 0.5f * (*(f32 *)(w + 0x10) + *(f32 *)(w + 0x1c));
    mid.z = 0.5f * (*(f32 *)(w + 0x14) + *(f32 *)(w + 0x20));
    dispEntry(5, 13, func_800a6e44, eff, dispCalcZ(&mid));
}

}
