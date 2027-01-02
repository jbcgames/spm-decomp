#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *gp;

extern u8 *camGetPtr(s32);
extern s32 func_800611cc(void);
extern f64 sin(f64);
extern f64 cos(f64);
extern f64 pow(f64, f64);
extern s32 irand(s32);
extern f32 dispCalcZ(Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_800b1c2c(s32, void *);

void func_800b1894(u8 *eff);

void func_800b1894(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    f32 dt = *(f32 *)(gp + 0x1c);
    s32 i;
    Vec zero;

    if (func_800611cc()) {
        return;
    }

    for (i = 0; i < 3; i++) {
        u8 *p = w + i * 0x1c;
        f32 s1 = (f32)sin(0.017453292519943295 * (f64)(*(s16 *)(p + 0x1e) * 2));
        f32 s2;

        *(f32 *)(p + 0x18) += (0.5f * -0.05f) * dt;
        *(f32 *)(p + 0x14) += (0.5f * (0.2f * s1)) * dt;
        *(f32 *)(p + 0x14) *= (f32)pow(0.949999988079071, (f64)dt);
        s2 = (f32)sin(0.017453292519943295 * (f64)*(s16 *)(p + 0x1e));
        *(f32 *)(p + 0x18) *= (f32)pow((f64)(0.02f * s2 + 0.98f), (f64)dt);

        *(s16 *)(p + 0x20) = (s16)((f32)*(s16 *)(p + 0x20) + dt * (f32)(irand(50) - 25));
        *(s16 *)(p + 0x1e) = (s16)((f32)*(s16 *)(p + 0x1e) + dt * (0.5f * (10.0f * (f32)sin(0.017453292519943295 * (f64)*(s16 *)(p + 0x20)))));
        *(s16 *)(p + 0x1c) = (s16)((f32)*(s16 *)(p + 0x1c) + dt * (0.5f * (10.0f * (f32)cos(0.017453292519943295 * (f64)(*(s16 *)(p + 0x20) / 2)))));

        *(f32 *)(p + 8) += dt * *(f32 *)(p + 0x14);
        *(f32 *)(p + 0xc) += dt * *(f32 *)(p + 0x18);

        if (*(f32 *)(p + 8) < *(f32 *)(cam + 0x168) - 300.0f) {
            *(f32 *)(p + 8) = *(f32 *)(cam + 0x168) + 300.0f;
        }
        if (*(f32 *)(p + 8) > *(f32 *)(cam + 0x168) + 300.0f) {
            *(f32 *)(p + 8) = *(f32 *)(cam + 0x168) - 300.0f;
        }
        if (*(f32 *)(p + 0xc) < *(f32 *)(cam + 0x16c) - 200.0f) {
            *(f32 *)(p + 0xc) = *(f32 *)(cam + 0x16c) + 300.0f;
        }
    }

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    dispEntry(5, 0xa, (void *)func_800b1c2c, eff, dispCalcZ(&zero));
}

}
