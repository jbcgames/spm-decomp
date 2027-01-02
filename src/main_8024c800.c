#include <common.h>

extern "C" {

extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);

void func_8024c800(u8 *arg);

void func_8024c800(u8 *arg)
{
    u8 *wp;
    *(u16 *)(arg + 0) |= 4U;
    *(s32 *)(arg + 8) = 0;
    wp = __memAlloc(1, 0x94);
    *(u8 **)(arg + 0xc) = wp;
    memset(wp, 0, 0x94);
    *(s32 *)(wp + 0) = 0;
    *(s32 *)(wp + 0x1c) = -1;
    *(f32 *)(wp + 0x30) = 1.0f;
    *(u8 *)(wp + 0x38) = 0;
    *(f32 *)(wp + 0x28) = 15.0f;
    *(f32 *)(wp + 0x24) = 0.0f;
    *(u8 *)(wp + 0xc) = 0;
}

} // extern "C"
