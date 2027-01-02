#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern void effDelete(void *);
extern f32 frand(f32);
extern void sincosf(f32, f32 *, f32 *);
extern void func_80061eb8(void *, s32, f32 *, f32 *, f32 *, s32, void *, void *, s32, void *, void *, f32, f32);
extern f32 dispCalcZ(const Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_800a5ce0(s32, void *);

void func_800a5978(u8 *eff);

void func_800a5978(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    u16 flags = *(u16 *)eff;

    if (flags & 4) {
        *(u16 *)eff = (u16)(flags & ~4);
        effDelete(eff);
        return;
    }

    if (*(s32 *)(w + 0x28) == 0) {
        if (*(s32 *)(w + 0x24) > *(s32 *)(w + 0x20)) {
            (*(s32 *)(w + 0x28))++;
            *(s32 *)(w + 0x24) = 0;
        }
    }

    (*(s32 *)(w + 0x24))++;

    for (s32 i = 0; i < 6; i++) {
        u8 *p = w + i * 0x18;
        if (*(s32 *)(w + 0x28) == 0 && *(u8 *)(p + 0x38) == 0) {
            if (*(s32 *)(w + 0x30) < 6) {
                continue;
            }
            *(s32 *)(w + 0x30) = 0;
            f32 s, c;
            s32 dur = *(s32 *)(w + 0x34);
            sincosf(frand(360.0f), &s, &c);
            *(s32 *)(p + 0x3c) = 0;
            *(f32 *)(p + 0x40) = -s * (f32)dur;
            *(f32 *)(p + 0x44) = -c * (f32)dur;
            *(f32 *)(p + 0x48) = s;
            *(f32 *)(p + 0x4c) = c;
            *(u8 *)(p + 0x38) = 1;
        }
        if (*(s32 *)(p + 0x3c) > *(s32 *)(w + 0x34)) {
            *(u8 *)(p + 0x38) = 0;
        } else {
            if (*(s32 *)(p + 0x3c) >= 0) {
                *(f32 *)(p + 0x40) += *(f32 *)(p + 0x48);
                *(f32 *)(p + 0x44) += *(f32 *)(p + 0x4c);
            }
            (*(s32 *)(p + 0x3c))++;
        }
    }

    (*(s32 *)(w + 0x30))++;

    for (s32 i = 0; i < 11; i++) {
        u8 *p = w + i * 0x18;
        if (*(s32 *)(w + 0x28) == 0 && *(u8 *)(p + 0xd4) == 0) {
            if (*(s32 *)(w + 0xcc) < 6) {
                continue;
            }
            *(s32 *)(w + 0xcc) = 0;
            f32 s, c;
            s32 dur = *(s32 *)(w + 0xd0);
            sincosf(frand(360.0f), &s, &c);
            *(s32 *)(p + 0xd8) = 0;
            *(f32 *)(p + 0xdc) = -s * (f32)dur;
            *(f32 *)(p + 0xe0) = -c * (f32)dur;
            *(f32 *)(p + 0xe4) = s;
            *(f32 *)(p + 0xe8) = c;
            *(u8 *)(p + 0xd4) = 1;
        }
        if (*(s32 *)(p + 0xd8) > *(s32 *)(w + 0xd0)) {
            *(u8 *)(p + 0xd4) = 0;
        } else {
            if (*(s32 *)(p + 0xd8) >= 0) {
                *(f32 *)(p + 0xdc) += *(f32 *)(p + 0xe4);
                *(f32 *)(p + 0xe0) += *(f32 *)(p + 0xe8);
            }
            (*(s32 *)(p + 0xd8))++;
        }
    }

    (*(s32 *)(w + 0xcc))++;

    *(f32 *)(w + 0x14) += 0.009999999776482582f;
    if (*(f32 *)(w + 0x14) > 1.0f) {
        *(f32 *)(w + 0x14) = 1.0f;
    }

    s32 t1, t2, t3, t4;
    func_80061eb8(w + 0x1dc, 1, (f32 *)(w + 4), (f32 *)(w + 8), (f32 *)(w + 0xc),
                  0, &t1, &t2, 0, &t3, &t4, 0.0f, 0.0f);

    Vec pos, pos2;
    pos.x = *(f32 *)(w + 4);
    pos.y = *(f32 *)(w + 8);
    pos.z = *(f32 *)(w + 0xc);
    pos2 = pos;
    dispEntry(5, 0xd, (void *)func_800a5ce0, eff, dispCalcZ(&pos2));
}

}
