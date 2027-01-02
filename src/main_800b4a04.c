#include <common.h>

extern "C" {

extern char lbl_8032a820[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800b4d10(u8 *eff);
extern s32 func_8005fc64(const char *a, const char *b);
extern s32 func_8005fe84(void);

u8 *func_800b4a04(f32 a, f32 b, f32 c, f32 d, f32 e);

u8 *func_800b4a04(f32 a, f32 b, f32 c, f32 d, f32 e)
{
    u8 *eff = effEntry();
    u8 *wp;
    *(void **)(eff + 0x14) = lbl_8032a820;
    wp = __memAlloc(4, 0x2c);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800b4d10;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0x1c) = func_8005fc64(lbl_8032a820 + 0xe, lbl_8032a820 + 0x18);
    *(s32 *)(wp + 4) = 0;
    *(f32 *)(wp + 8) = a;
    *(f32 *)(wp + 0xc) = b;
    *(f32 *)(wp + 0x10) = c;
    *(f32 *)(wp + 0x14) = d;
    *(f32 *)(wp + 0x18) = e;
    *(s32 *)(wp + 0) = 0;
    *(s32 *)(wp + 0x20) = func_8005fe84();
    *(s32 *)(wp + 0x24) = 0;
    *(u8 *)(wp + 0x28) = 0;
    return eff;
}

} // extern "C"
