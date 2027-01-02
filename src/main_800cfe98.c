#include <common.h>

extern "C" {

extern u8 lbl_8032bce0[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800cff50(u8 *eff);

u8 *func_800cfe98(f32 a, f32 b, f32 c, f32 d);

u8 *func_800cfe98(f32 a, f32 b, f32 c, f32 d)
{
    u8 *eff = effEntry();
    s32 count = 1;
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032bce0;
    *(s32 *)(eff + 8) = count;
    wp = __memAlloc(4, count * 0x1c);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800cff50;
    *(u16 *)(eff + 0) |= 2U;
    *(f32 *)(wp + 0) = a;
    *(f32 *)(wp + 4) = b;
    *(f32 *)(wp + 8) = c;
    *(f32 *)(wp + 0xc) = d;
    *(s32 *)(wp + 0x10) = -1;
    *(u8 *)(wp + 0x14) = 0;
    *(u16 *)(wp + 0x16) = 0;
    *(u16 *)(wp + 0x18) = 0;
    *(u8 *)(wp + 0x15) = 0;
    return eff;
}

} // extern "C"
