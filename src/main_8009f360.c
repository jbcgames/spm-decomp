#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

void effDelete(u8 *);
f32 frand(f32);
s32 irand(s32);
f32 dispCalcZ(Vec *);
void dispEntry(s32, s32, void (*)(s32, void *), void *, f32);
void func_8009f67c(s32, void *);

void func_8009f360(u8 *eff);

void func_8009f360(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    s32 i;
    u8 *p;
    Vec pos;

    if (*(u16 *)eff & 4) {
        *(u16 *)eff &= ~4;
        *(s32 *)(w + 0x2c) = 1;
    }

    switch (*(s32 *)(w + 0x10)) {
        case 0:
            if (*(s32 *)(w + 0) > *(s32 *)(w + 4)) {
                *(s32 *)(w + 0) = 0;
                *(s32 *)(w + 0x10) += 1;
            }
            break;
        case 1:
            if (*(s32 *)(w + 0) > *(s32 *)(w + 8)) {
                *(s32 *)(w + 0) = 0;
                if (*(s32 *)(w + 0x2c) != 0) {
                    *(s32 *)(w + 0x10) += 1;
                }
            }
            break;
        case 2: {
            s32 active = 0;
            if (*(u8 *)(w + 0x4e) != 0) active++;
            if (*(u8 *)(w + 0x66) != 0) active++;
            if (*(u8 *)(w + 0x7e) != 0) active++;
            if (*(u8 *)(w + 0x96) != 0) active++;
            if (*(s32 *)(w + 0) > *(s32 *)(w + 0xc) && active == 0) {
                effDelete(eff);
                return;
            }
            break;
        }
    }

    *(s32 *)(w + 0) += 1;
    p = w;
    for (i = 0; i < 4; i++, p += 0x18) {
        if (*(f32 *)(p + 0x48) < 0.0f && *(f32 *)(p + 0x40) <= 0.0f) {
            if ((u32)*(s32 *)(w + 0x10) <= 1) {
                *(f32 *)(p + 0x3c) = -14.0f - frand(8.0f);
                *(f32 *)(p + 0x40) = 0.0f;
                *(s16 *)(p + 0x4c) = (s16)-irand(4);
                *(f32 *)(p + 0x44) = -frand(1.0f) - 0.3f;
                *(f32 *)(p + 0x48) = 0.8f + frand(1.2f);
            } else {
                *(u8 *)(p + 0x4e) = 0;
            }
        }
        *(s16 *)(p + 0x4c) += 1;
        *(f32 *)(p + 0x50) = 0.2f * *(f32 *)(p + 0x40);
        if (*(f32 *)(p + 0x50) < 0.0f) {
            *(f32 *)(p + 0x50) = 0.0f;
        } else if (*(f32 *)(p + 0x50) > 1.0f) {
            *(f32 *)(p + 0x50) = 1.0f;
        }
        if (*(s16 *)(p + 0x4c) > 0) {
            *(f32 *)(p + 0x3c) += *(f32 *)(p + 0x44);
            *(f32 *)(p + 0x40) += *(f32 *)(p + 0x48);
            *(f32 *)(p + 0x48) -= 0.05f;
        }
    }

    pos = *(Vec *)(w + 0x14);
    dispEntry(5, 13, func_8009f67c, eff, dispCalcZ(&pos));
}

}
