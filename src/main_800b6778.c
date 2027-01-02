#include <common.h>

extern "C" {

extern u8 *lbl_805ae8b0;
extern u8 *camGetPtr(s32 id);

void func_800b6778(f32 a, f32 x, f32 y, f32 z);

void func_800b6778(f32 a, f32 x, f32 y, f32 z)
{
    u8 *cam = camGetPtr(5);
    if (lbl_805ae8b0 != NULL) {
        u8 *wp = *(u8 **)(lbl_805ae8b0 + 0xc);
        f32 v[3];
        f32 w = *(f32 *)(cam + 0x168);
        f32 h = *(f32 *)(cam + 0x16c);
        v[0] = (w - 0.8f * w) + x;
        v[1] = (h - (h * *(f32 *)(wp + 0x2c) + (40.0f * (1.0f - *(f32 *)(wp + 0x28)) + 50.0f))) + y;
        v[2] = 0.0f + z;
        *(f32 *)(wp + 0x938) = v[0] * a;
        *(f32 *)(wp + 0x93c) = v[1] * a;
        *(f32 *)(wp + 0x940) = v[2] * a;
    }
}

} // extern "C"
