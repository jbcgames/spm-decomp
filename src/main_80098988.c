#include <common.h>

extern "C" {

extern s16 lbl_80329488[];

void func_80098988(u8 *arg, s32 unused, s32 idx, f32 f);

void func_80098988(u8 *arg, s32 unused, s32 idx, f32 f)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    (void)unused;
    *(u8 *)(wp + 0x30) = 0;
    *(s16 *)(wp + 0x32) = (s16)-f;
    *(s16 *)(wp + 0x34) = lbl_80329488[idx];
}

} // extern "C"
