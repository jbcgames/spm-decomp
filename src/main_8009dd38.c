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

extern s32 irand(s32);
extern f32 frand(f32);
extern f64 cos(f64);
extern f64 sin(f64);
extern void func_8009ea30(u8 *, s32);
extern void func_8009e8e4(u8 *, s32);
extern void effDelete(u8 *);
extern f32 dispCalcZ(Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_8009e160(s32, void *);

void func_8009dd38(u8 *eff);

void func_8009dd38(u8 *eff) {
    u8 *w = PTR(eff, 0xc);
    s32 alive = 0;
    s32 i;

    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= (u16)~4;
        U8(w, 0x20) = 1;
    }

    if (S32(w, 8) < 1000 && S32(w, 4) > S32(w, 8)) {
        U8(w, 0x20) = 1;
    }

    if (U8(w, 0x20) == 0 && --S32(w, 0x44) <= 0) {
        s32 n = S32(w, 0x40);
        for (i = 0; i < n; i++) {
            u8 *p = w + i * 0x1c;
            if (U8(p, 0x48) == 0) {
                f32 a = 0.017453292f * (F32(w, 0x1c) - (f32)irand(20));
                f32 s = 11.0f + 0.1f * (f32)irand(10);
                f32 vx = s * (f32)cos((f64)a);
                f32 vy = s * (f32)sin((f64)a);
                f32 r = frand(3.0f) - 1.5f;
                U8(p, 0x48) = 1;
                U8(p, 0x49) = 0;
                F32(p, 0x4c) = F32(w, 0xc);
                F32(p, 0x50) = F32(w, 0x10);
                F32(p, 0x54) = F32(w, 0x14);
                F32(p, 0x58) = vx * F32(w, 0x24) + r * F32(w, 0x30);
                F32(p, 0x5c) = vy;
                F32(p, 0x60) = vx * F32(w, 0x2c) + r * F32(w, 0x38);
                S32(w, 0x44) = 2;
                break;
            }
        }
    }

    for (i = 0; i < S32(w, 0x40); i++) {
        u8 *p = w + i * 0x1c;
        if (U8(p, 0x48) != 0) {
            if ((s32)U8(p, 0x49) > S32(w, 0x3c)) {
                U8(p, 0x48) = 0;
            } else {
                func_8009ea30(w, i);
                alive++;
            }
        }
    }

    for (i = 0; i < S32(w, 0x3d0); i++) {
        u8 *p = w + i * 0x20;
        if (U8(p, 0x3d4) != 0) {
            if ((s32)U8(p, 0x3d5) > S32(w, 0x3cc)) {
                U8(p, 0x3d4) = 0;
            } else {
                func_8009e8e4(w, i);
                alive++;
            }
        }
    }

    for (i = 0; i < S32(w, 0xbdc); i++) {
        u8 *p = w + i * 0x20;
        if (U8(p, 0xbe0) != 0) {
            if ((s32)U8(p, 0xbe1) > S32(w, 0xbd8)) {
                U8(p, 0xbe0) = 0;
            } else {
                alive++;
                F32(p, 0xbf4) *= 0.9f;
                F32(p, 0xbf8) *= 0.9f;
                F32(p, 0xbfc) *= 0.9f;
                F32(p, 0xbe4) += F32(p, 0xbf4);
                F32(p, 0xbe8) += F32(p, 0xbf8);
                F32(p, 0xbec) += F32(p, 0xbfc);
                U8(p, 0xbe1)++;
            }
        }
    }

    for (i = 0; i < S32(w, 0xfe8); i++) {
        u8 *p = w + i * 0x20;
        if (U8(p, 0xfec) != 0) {
            if ((s32)U8(p, 0xfed) > S32(w, 0xfe4)) {
                U8(p, 0xfec) = 0;
            } else {
                alive++;
                F32(p, 0x1000) *= 0.9f;
                F32(p, 0x1004) *= 0.9f;
                F32(p, 0x1008) *= 0.9f;
                F32(p, 0xff0) += F32(p, 0x1000);
                F32(p, 0xff4) += F32(p, 0x1004);
                F32(p, 0xff8) += F32(p, 0x1008);
                U8(p, 0xfed)++;
            }
        }
    }

    if (U8(w, 0x20) != 0 && alive == 0) {
        effDelete(eff);
    } else {
        S32(w, 4)++;
        dispEntry(5, 0xd, (void *)func_8009e160, eff, dispCalcZ((Vec *)(w + 0xc)));
    }
}
