#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };

void func_800d109c(u8 *arg, f64 x, f64 y, f64 z);

void func_800d109c(u8 *arg, f64 x, f64 y, f64 z)
{
    struct Vec3 v = { (f32)x, (f32)y, (f32)z };
    u8 *wp = *(u8 **)(arg + 0xc);
    *(f32 *)(wp + 4) = v.x;
    *(f32 *)(wp + 8) = v.y;
    *(f32 *)(wp + 12) = v.z;
}

} // extern "C"
