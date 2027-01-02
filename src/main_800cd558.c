#include <common.h>

extern "C" {

extern char lbl_8032bba8[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800cd660(u8 *eff);

u8 *func_800cd558(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z);

u8 *func_800cd558(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032bba8;
    *(s32 *)(eff + 8) = 1;
    wp = __memAlloc(4, 0x2c);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800cd660;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0) = a;
    *(f32 *)(wp + 4) = x;
    *(f32 *)(wp + 8) = y;
    *(f32 *)(wp + 0xc) = z;
    *(f32 *)(wp + 0x18) = 0.0f;
    *(f32 *)(wp + 0x14) = 1.0f;
    *(f32 *)(wp + 0x10) = 1.0f;
    *(s32 *)(wp + 0x1c) = b;
    *(s32 *)(wp + 0x20) = c;
    *(s32 *)(wp + 0x24) = 0;
    *(u8 *)(wp + 0x28) = 0xff;
    return eff;
}

} // extern "C"
