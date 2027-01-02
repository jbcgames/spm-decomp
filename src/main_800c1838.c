#include <common.h>

extern "C" {

extern char lbl_8032b518[];
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void func_800c1944(u8 *eff);
extern s32 func_8005fc64(const char *a, const char *b);
extern s32 func_8005fe84(s32 id);
extern void func_80063198(void *w);

u8 *func_800c1838(s32 a, f32 x, f32 y, f32 z);

u8 *func_800c1838(s32 a, f32 x, f32 y, f32 z)
{
    u8 *eff = effEntry();
    u8 *wp;
    s32 id;
    *(void **)(eff + 0x14) = lbl_8032b518;
    wp = __memAlloc(4, 0x3c);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800c1944;
    *(u16 *)(eff + 0) |= 2U;
    id = func_8005fc64(lbl_8032b518, lbl_8032b518 + 0xf);
    *(s32 *)(wp + 0xc) = id;
    *(f32 *)(wp + 0) = x;
    *(f32 *)(wp + 4) = y;
    *(f32 *)(wp + 8) = z;
    *(s32 *)(wp + 0x10) = 0;
    *(s32 *)(wp + 0x14) = func_8005fe84(id);
    *(s32 *)(wp + 0x34) = a;
    *(f32 *)(wp + 0x38) = 0.0f;
    func_80063198(wp + 0x18);
    return eff;
}

} // extern "C"
