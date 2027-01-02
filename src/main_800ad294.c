#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

extern void effDelete(void *);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXMultVec(Mtx, const Vec *, Vec *);
extern f32 dispCalcZ(const Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_800ad5f8(s32, void *);
extern void func_800ad920(s32, void *);

void func_800ad294(u8 *eff);

void func_800ad294(u8 *eff) {
    u8 *work = *(u8 **)(eff + 0xc);
    u16 flags = *(u16 *)eff;

    if (flags & 4) {
        *(u16 *)eff = (u16)(flags & ~4);
        effDelete(eff);
        return;
    }

    s32 t = ++(*(s32 *)(work + 0x1c));
    if (t == 10 || t == 20 || t == 40) {
        s32 r;
        if (t == 10) {
            r = 21;
        } else if (t == 20) {
            r = 35;
        } else {
            r = 48;
        }
        f32 fr = (f32)r;
        for (s32 i = 0; i < *(s32 *)(work + 0x20); i++) {
            for (s32 j = 0; j < 30; j++) {
                if (*(u8 *)(work + j * 0x10 + 0x8c) == 0) {
                    Vec v;
                    Mtx m1, m2;
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 0.0f;
                    v.y = 2.0f * fr;
                    PSMTXRotRad(m1, 'z', 0.01745329238474369f * *(f32 *)(work + i * 0xc + 0x2c));
                    PSMTXRotRad(m2, 'y', 0.01745329238474369f * *(f32 *)(work + i * 0xc + 0x28));
                    PSMTXConcat(m1, m2, m1);
                    PSMTXRotRad(m2, 'x', 0.01745329238474369f * *(f32 *)(work + i * 0xc + 0x24));
                    PSMTXConcat(m1, m2, m1);
                    PSMTXMultVec(m1, &v, &v);
                    u8 *slot = work + j * 0x10;
                    *(u8 *)(slot + 0x8c) = 1;
                    *(u8 *)(slot + 0x8d) = (u8)i;
                    *(s16 *)(slot + 0x8e) = 0;
                    *(f32 *)(slot + 0x90) = v.x;
                    *(f32 *)(slot + 0x94) = v.y;
                    *(f32 *)(slot + 0x98) = v.z;
                    break;
                }
            }
        }
    }

    for (s32 i = 0; i < 30; i++) {
        u8 *slot = work + i * 0x10;
        if (*(u8 *)(slot + 0x8c) != 0) {
            if (*(s16 *)(slot + 0x8e) > *(s32 *)(work + 0x88)) {
                *(u8 *)(slot + 0x8c) = 0;
            } else {
                (*(s16 *)(slot + 0x8e))++;
            }
        }
    }

    (*(s32 *)(work + 0x270))++;
    (*(s32 *)(work + 0x27c))++;

    Vec pos, pos2;
    pos.x = *(f32 *)(work + 4);
    pos.y = *(f32 *)(work + 8);
    pos.z = *(f32 *)(work + 0xc);
    pos2 = pos;
    dispEntry(7, 0xd, (void *)func_800ad5f8, eff, dispCalcZ(&pos2));
    dispEntry(0xb, 0, (void *)func_800ad920, eff, dispCalcZ(&pos2));
}

}
