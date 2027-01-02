#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 irand(s32 max);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern f32 frand(f32 max);

void func_8009e5f4(u8 *data, s32 idx, const Vec *pos);

void func_8009e5f4(u8 *data, s32 idx, const Vec *pos) {
    f32 rad = 0.01745329238474369f * ((*(f32 *)(data + 0x1c) + (f32)irand(60)) - 30.0f);
    f32 spd = 0.2f * (f32)(irand(50) + 10);
    f32 vx = spd * (f32)cos(rad);
    f32 vy = spd * (f32)sin(rad);
    f32 s = frand(6.0f) - 3.0f;
    u8 *p = data + idx * 0x20;
    *(u8 *)(p + 0xbe0) = 1;
    *(f32 *)(p + 0xbf4) = vx * *(f32 *)(data + 0x24) + s * *(f32 *)(data + 0x30);
    *(f32 *)(p + 0xbf8) = vy;
    *(f32 *)(p + 0xbfc) = vx * *(f32 *)(data + 0x2c) + s * *(f32 *)(data + 0x38);
    *(f32 *)(p + 0xbf0) = (f32)irand(360);
    *(f32 *)(p + 0xbe4) = pos->x;
    *(f32 *)(p + 0xbe8) = pos->y;
    *(f32 *)(p + 0xbec) = pos->z;
    *(u8 *)(p + 0xbe1) = 0;
}

} // extern "C"
