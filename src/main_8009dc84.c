#include <common.h>

extern "C" {

extern f64 cos(f64 x);
extern f64 sin(f64 x);

void func_8009dc84(u8 *arg, f32 deg);

void func_8009dc84(u8 *arg, f32 deg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    f32 rad = 3.1415927f * (deg / 180.0f);
    *(f32 *)(wp + 0x24) = -(f32)cos(rad);
    *(f32 *)(wp + 0x2c) = (f32)sin(rad);
    *(f32 *)(wp + 0x30) = -(f32)sin(rad);
    *(f32 *)(wp + 0x38) = (f32)cos(rad);
    *(f32 *)(wp + 0x18) = deg;
}

} // extern "C"
