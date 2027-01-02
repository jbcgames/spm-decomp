#include <common.h>

extern "C" {

void func_800a91c4(u8 *arg, u32 val);

void func_800a91c4(u8 *arg, u32 val)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    *(f32 *)(wp + 0x44) = (f32)val / 255.0f;
    if (*(f32 *)(wp + 0x44) > 1.0f) {
        *(f32 *)(wp + 0x44) = 1.0f;
    } else if (*(f32 *)(wp + 0x44) < 0.0f) {
        *(f32 *)(wp + 0x44) = 0.0f;
    }
}

} // extern "C"
