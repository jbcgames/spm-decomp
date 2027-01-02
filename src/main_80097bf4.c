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

extern void effDelete(u8 *);
extern f32 frand(f32);
extern void sincosf(f32, f32 *, f32 *);
extern f32 dispCalcZ(Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_80098024(s32, void *);

void func_80097bf4(u8 *eff);

void func_80097bf4(u8 *eff) {
    u8 *w = PTR(eff, 0xc);
    s32 i;
    Vec pos;

    switch (S32(w, 4)) {
        case 0:
            if (U16(eff, 0) & 4) {
                U16(eff, 0) &= (u16)~4;
                S32(w, 4)++;
            }
            break;
        case 1: {
            s32 cnt = 0;
            for (i = 0; i < 6; i++) {
                if (S32(w + i * 0x1c, 0x44) > 30) {
                    cnt++;
                }
            }
            if (cnt == 6) {
                S32(w, 4)++;
                S32(w, 8) = 0;
            }
            break;
        }
        case 2:
            if (S32(w, 8) < 10) {
                S32(w, 8)++;
            } else {
                for (i = 0; i < 6; i++) {
                    S32(w + i * 0x1c, 0x30) = 0;
                }
                for (i = 0; i < 6; i++) {
                    S32(w + i * 0x18, 0xe8) = 1;
                }
                S32(w, 0xd8) = 1;
                S16(w, 0xe0) = 1;
                S32(w, 4)++;
            }
            break;
        case 3:
            if (S16(w, 0xdc) > S16(w, 0xde) - 32) {
                F32(w, 0xe4) = (f32)(S16(w, 0xde) - S16(w, 0xdc)) * 0.03125f;
            }
            if (S16(w, 0xdc) > S16(w, 0xde)) {
                effDelete(eff);
                return;
            }
            break;
    }

    for (i = 0; i < 6; i++) {
        u8 *p = w + i * 0x1c;
        if (S32(p, 0x30) != 0) {
            if (S32(p, 0x44) > 30) {
                if (S32(w, 4) == 0) {
                    f32 s, c;
                    S32(p, 0x48) = S32(w, 0x28) % 8;
                    S32(w, 0x28)++;
                    S32(p, 0x44) = 0;
                    sincosf(frand(360.0f), &s, &c);
                    F32(p, 0x34) = s * 150.0f;
                    F32(p, 0x38) = c * 150.0f;
                    F32(p, 0x3c) = -F32(p, 0x34) / 30.0f;
                    F32(p, 0x40) = -F32(p, 0x38) / 30.0f;
                } else {
                    F32(p, 0x34) = 0.0f;
                    F32(p, 0x38) = 0.0f;
                    F32(p, 0x3c) = 0.0f;
                    F32(p, 0x40) = 0.0f;
                }
            }
            if (S32(p, 0x44) >= 0) {
                F32(p, 0x34) += F32(p, 0x3c);
                F32(p, 0x38) += F32(p, 0x40);
            }
            S32(p, 0x44)++;
        }
    }

    for (i = 0; i < 6; i++) {
        u8 *q = w + i * 0x18;
        if (S32(q, 0xe8) != 0) {
            if (S32(q, 0xfc) > 60) {
                S32(q, 0xfc) = 0;
                F32(q, 0xec) = frand(360.0f);
                F32(q, 0xf0) = frand(360.0f);
                F32(q, 0xf4) = frand(3.0f) - 1.5f;
                F32(q, 0xf8) = frand(3.0f) - 1.5f;
            }
            if (S32(q, 0xfc) >= 0) {
                F32(q, 0xec) += F32(q, 0xf4);
                F32(q, 0xf0) += F32(q, 0xf8);
            }
            S32(q, 0xfc)++;
        }
    }

    if (S32(w, 0xd8) != 0) {
        S16(w, 0xdc)++;
    }
    if (S16(w, 0xe0) != 0) {
        S16(w, 0xe2)++;
    }
    U8(w, 0x2c) += 10;

    pos.x = F32(w, 0x14);
    pos.y = F32(w, 0x18);
    pos.z = F32(w, 0x1c);
    dispEntry(7, 0xd, (void *)func_80098024, eff, dispCalcZ(&pos));
}
