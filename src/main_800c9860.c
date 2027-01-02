#include <common.h>

extern "C" {

void func_800c9860(u8 *arg, f32 a, f32 b, u8 c);

void func_800c9860(u8 *arg, f32 a, f32 b, u8 c)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    *(s32 *)(wp + 0x40) = 1;
    *(f32 *)(wp + 0x44) = (f32)(s16)a;
    *(f32 *)(wp + 0x48) = (f32)(s16)b;
    *(u8 *)(wp + 0x4c) = c;
}

} // extern "C"
