#include <common.h>

extern "C" {

extern u8 lbl_8032b198[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800b9ac8(u8 *eff);

u8 *func_800b99f4(s32 a, s32 b);

u8 *func_800b99f4(s32 a, s32 b)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032b198;
    wp = __memAlloc(4, 0x38);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800b9ac8;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0x28) = 0;
    *(s32 *)(wp + 8) = a;
    *(s32 *)(wp + 0xc) = b;
    *(u8 *)(wp + 0x2c) = 0;
    *(f32 *)(wp + 0x30) = 1.0f;
    *(s32 *)(wp + 0x34) = 0;
    return eff;
}

} // extern "C"
