#include <common.h>

extern "C" {

typedef struct Sub800A5198 {
    s16 active;  // 0x00 (0x28)
    s16 timer;   // 0x02 (0x2a)
    f32 unk_04;  // 0x04 (0x2c)
    f32 unk_08;  // 0x08 (0x30)
    f32 unk_0c;  // 0x0c (0x34)
    f32 unk_10;  // 0x10 (0x38)
    f32 unk_14;  // 0x14 (0x3c)
    f32 unk_18;  // 0x18 (0x40)
} Sub800A5198;

typedef struct Work800A5198 {
    u8 pad_00[0x4];
    f32 pos[3];         // 0x04
    f32 alpha;          // 0x10
    s16 unk_14;         // 0x14
    u8 pad_16[0x2];
    u8 unk_18;          // 0x18
    u8 pad_19[0x3];
    s32 unk_1c;         // 0x1c
    u8 pad_20[0x8];
    Sub800A5198 sub[3]; // 0x28 (3 * 0x1c = 0x54 -> 0x7c)
    u8 pad_7c[0x4];
    s16 unk_80;         // 0x80
    u8 pad_82[0x2];
    f32 unk_84;         // 0x84
    f32 unk_88;         // 0x88
} Work800A5198;

typedef struct Eff800A5198 {
    u16 flags;          // 0x00
    u8 pad_02[0xa];
    Work800A5198 * work; // 0x0c
} Eff800A5198;

extern f32 frand(f32 max);
extern s32 irand(s32 max);
extern f64 cos(f64 x);
extern void effDelete(Eff800A5198 * eff);
extern f32 dispCalcZ(void * pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);
extern s32 func_800633fc(void);
extern void func_800a54cc(s32 camId, void * param);
extern void func_800a573c(s32 camId, void * param);

void func_800a5198(Eff800A5198 * eff);

void func_800a5198(Eff800A5198 * eff) {
    Work800A5198 * w = eff->work;

    if (eff->flags & 4) {
        eff->flags &= ~4;
        w->unk_18 = 1;
    }

    if (w->unk_1c < 10000 && w->unk_80 > w->unk_1c) {
        w->unk_18 = 1;
    }

    w->unk_14--;
    if (w->unk_14 < 0) {
        for (s32 i = 0; i < 3; i++) {
            if (w->sub[i].active == 0) {
                w->sub[i].active = 1;
                w->sub[i].unk_14 = frand(360.0f);
                w->sub[i].unk_18 = 0.5f * (5.0f + frand(10.0f));
                if (irand(1) != 0) {
                    w->sub[i].unk_18 *= -1.0f;
                }
                w->sub[i].unk_04 = 0.0f;
                w->sub[i].unk_08 = 2.0f * ((10.0f + frand(5.0f)) / 40.0f);
                w->sub[i].unk_10 = 1.0f + frand(0.5f);
                w->sub[i].timer = 0;
                w->unk_14 = 16;
                break;
            }
        }
    }

    w->unk_88 = -0.70000005f * (f32)cos(1.5707963705062866f * (f32)w->unk_80 / 10.0f) + 2.2f;
    w->unk_84 = 10.0f;
    w->unk_80++;

    for (s32 i = 0; i < 3; i++) {
        if (w->sub[i].active != 0) {
            if (w->sub[i].timer >= 40) {
                w->sub[i].active = 0;
            } else {
                if (w->sub[i].timer < 10) {
                    w->sub[i].unk_0c = 0.1f * ((w->sub[i].unk_10 - 0.5f) * (f32)w->sub[i].timer) + 0.5f;
                } else {
                    w->sub[i].unk_0c = w->sub[i].unk_10 * (1.0f - (f32)(w->sub[i].timer - 10) / 30.0f);
                }
                w->sub[i].unk_04 += w->sub[i].unk_08;
                w->sub[i].unk_14 += w->sub[i].unk_18;
                w->sub[i].timer++;
            }
        }
    }

    if (w->unk_18 != 0) {
        w->alpha -= 1.0f / 60.0f;
        if (w->alpha <= 0.0f) {
            effDelete(eff);
            return;
        }
    }

    dispEntry(5, 0xd, dispCalcZ(&w->pos), func_800a54cc, eff);
    if (func_800633fc() >= 0) {
        dispEntry(1, 0xd, dispCalcZ(&w->pos), func_800a573c, eff);
    }
}

}
