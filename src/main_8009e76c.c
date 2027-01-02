#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern f32 frand(f32 max);
extern f64 cos(f64 x);
extern f64 sin(f64 x);

void func_8009e76c(u8 *wp, s32 idx, const f32 *pos);

void func_8009e76c(u8 *wp, s32 idx, const f32 *pos) {
    f32 ang = 0.01745329238474369f * ((*(f32 *)(wp + 0x1c) + (f32)irand(0x3c)) - 30.0f);
    f32 spd = 0.20000000298023224f * (f32)(irand(0x32) + 10);
    f32 vx = spd * (f32)cos(ang);
    f32 vy = spd * (f32)sin(ang);
    f32 r = frand(6.0f) - 3.0f;
    u8 *p = wp + (idx << 5);
    *(u8 *)(p + 0xfec) = 1;
    *(f32 *)(p + 0x1000) = vx * *(f32 *)(wp + 0x24) + r * *(f32 *)(wp + 0x30);
    *(f32 *)(p + 0x1004) = vy;
    *(f32 *)(p + 0x1008) = vx * *(f32 *)(wp + 0x2c) + r * *(f32 *)(wp + 0x38);
    *(f32 *)(p + 0xffc) = (f32)irand(0x168);
    *(f32 *)(p + 0xff0) = pos[0];
    *(f32 *)(p + 0xff4) = pos[1];
    *(f32 *)(p + 0xff8) = pos[2];
    *(u8 *)(p + 0xfed) = 0;
}

} // extern "C"
