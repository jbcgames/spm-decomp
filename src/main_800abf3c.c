#include <common.h>

extern "C" {

extern u8 lbl_8032a338[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800ac00c(u8 *eff);

u8 *func_800abf3c(s32 a, f32 x, f32 y);

u8 *func_800abf3c(s32 a, f32 x, f32 y)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032a338;
    wp = __memAlloc(4, 0x7e8);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800ac00c;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0x14) = 0;
    *(s32 *)(wp + 8) = a;
    *(u8 *)(wp + 0x18) = 0;
    *(u8 *)(wp + 0x19) = 0;
    *(u8 *)(wp + 0x1a) = 0;
    *(f32 *)(wp + 0x1c) = x;
    *(f32 *)(wp + 0x20) = y;
    return eff;
}

} // extern "C"
