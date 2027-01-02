#include <common.h>

extern "C" {

extern u8 lbl_8032b7d8[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800c99a8(u8 *eff);

u8 *func_800c98d8(s32 type, s32 b);

u8 *func_800c98d8(s32 type, s32 b)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032b7d8;
    *(s32 *)(eff + 8) = 1;
    wp = __memAlloc(4, *(s32 *)(eff + 8) * 0x2c);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800c99a8;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0) = type;
    *(f32 *)(wp + 0x10) = 0.0f;
    *(s32 *)(wp + 0x1c) = b;
    *(s32 *)(wp + 0x20) = 5;
    *(f32 *)(wp + 0x18) = 0.0f;
    *(s32 *)(wp + 0x24) = 1000;
    *(s32 *)(wp + 0x28) = 0xff;
    *(f32 *)(wp + 0x14) = 1.0f;
    if (type == 4 || type == 14) {
        *(f32 *)(wp + 0x18) = 1.0f;
    }
    return eff;
}

} // extern "C"
