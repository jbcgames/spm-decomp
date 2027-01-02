#include <common.h>

extern "C" {

extern u8 lbl_8032b2a8[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);
extern void func_800bc06c(u8 *eff);

u8 *func_800bbfa4(s32 a, f32 x, f32 y, f32 z, f32 w);

u8 *func_800bbfa4(s32 a, f32 x, f32 y, f32 z, f32 w)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032b2a8;
    *(s32 *)(eff + 8) = 1;
    wp = __memAlloc(4, 0x30);
    *(u8 **)(eff + 0xc) = wp;
    memset(wp, 0, 0x30);
    *(void **)(eff + 0x10) = (void *)func_800bc06c;
    *(s32 *)(wp + 0) = a;
    *(f32 *)(wp + 4) = x;
    *(f32 *)(wp + 8) = y;
    *(f32 *)(wp + 0xc) = z;
    *(f32 *)(wp + 0x14) = w;
    *(s32 *)(wp + 0x10) = 0;
    *(s32 *)(wp + 0x2c) = 0x40;
    return eff;
}

} // extern "C"
