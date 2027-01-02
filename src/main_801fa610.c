#include <common.h>

extern "C" {

struct RGBA { u8 r, g, b, a; };

void func_801fa610(u8 *p, u8 *out);

void func_801fa610(u8 *p, u8 *out)
{
    *(struct RGBA *)out = *(struct RGBA *)(p + 0x10);
    out[3] = (u8)(255.0f - (200.0f * *(f32 *)(p + 4)) / *(f32 *)(p + 8));
}

} // extern "C"
