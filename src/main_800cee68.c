#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *marioGetPtr(void);
extern void animPoseRelease(s32);
extern void effDelete(void *);
extern void animPoseMain(s32);
extern s32 rand(void);
extern f32 func_801317a0(void);
extern f32 func_801318f8(void);
extern f32 frand(f32);
extern f64 sin(f64);
extern f64 cos(f64);
extern f32 dispCalcZ(const Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_800cf1e0(s32, void *);

void func_800cee68(u8 *eff);

void func_800cee68(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    Vec pos;
    pos.x = *(f32 *)(w + 0xc);
    pos.y = *(f32 *)(w + 0x10);
    pos.z = *(f32 *)(w + 0x14);

    u16 flags = *(u16 *)eff;
    if (flags & 4) {
        *(u16 *)eff = (u16)(flags & ~4);
        *(s32 *)(w + 4) = 16;
    }

    *(f32 *)(w + 0xc) = *(f32 *)(marioGetPtr() + 0x5c);
    *(f32 *)(w + 0x10) = *(f32 *)(marioGetPtr() + 0x60);
    *(f32 *)(w + 0x14) = *(f32 *)(marioGetPtr() + 0x64);

    pos.x = *(f32 *)(w + 0xc);
    pos.y = *(f32 *)(w + 0x10);
    pos.z = *(f32 *)(w + 0x14);

    Vec pos2 = pos;
    (*(s32 *)(w + 4))--;
    (*(s32 *)(w + 8))++;
    if (*(s32 *)(w + 4) < 16) {
        *(s32 *)(w + 0x2c) = *(s32 *)(w + 4) * 15;
    }

    if (*(s32 *)(w + 4) < 0) {
        animPoseRelease(*(s32 *)(w + 0x34));
        effDelete(eff);
        return;
    }

    animPoseMain(*(s32 *)(w + 0x34));

    u8 *p = w + 0x38;
    for (s32 i = 1; i < *(s32 *)(eff + 8); i++, p += 0x38) {
        if (*(s32 *)(p + 0x30) != 0) {
            (*(s32 *)(p + 0x30))--;
            *(s32 *)(p + 0x2c) = 0;
        } else {
            *(f32 *)(p + 0x20) -= *(f32 *)(p + 0x24);
            *(f32 *)(p + 0xc) += *(f32 *)(p + 0x18);
            *(f32 *)(p + 0x10) += *(f32 *)(p + 0x20);
            *(f32 *)(p + 0x14) += *(f32 *)(p + 0x1c);
            if (*(f32 *)(p + 0x20) < 0.0f) {
                *(s32 *)(p + 0x2c) -= 2;
                if (*(s32 *)(p + 0x2c) < 0 || *(f32 *)(p + 0x10) < pos.y - 100.0f) {
                    f32 ang = (f32)(rand() % 360);
                    f32 rad = func_801317a0();
                    f32 h = func_801318f8();
                    *(f32 *)(p + 0xc) = -rad * 0.5f + frand(rad * 0.5f - (-rad * 0.5f));
                    *(f32 *)(p + 0x10) = frand(h);
                    *(f32 *)(p + 0x14) = -rad * 0.5f + frand(rad * 0.5f - (-rad * 0.5f));
                    *(f32 *)(p + 0x18) = 4.0f * (f32)sin(0.01745329238474369f * ang);
                    *(f32 *)(p + 0x1c) = 4.0f * (f32)cos(0.01745329238474369f * ang);
                    *(f32 *)(p + 0x20) = 14.0f;
                    *(f32 *)(p + 0x24) = 1.0f;
                    *(s32 *)(p + 0x2c) = 255;
                    *(s32 *)(p + 0x30) = 0;
                }
            } else {
                *(s32 *)(p + 0x2c) = 255;
            }
        }
    }

    dispEntry(5, 0xa, (void *)func_800cf1e0, eff, dispCalcZ(&pos));
}

}
