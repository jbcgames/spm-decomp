#include <common.h>

extern "C" {

extern void func_80063198(void *w);
extern void func_800631b8(void *w, s32 a, s32 b);
extern void func_80061eb8(void *w, s32 a, void *x, void *y, void *z, s32 b, s32 *c, s32 *d, f32 e, f32 f, s32 g, void *h, void *i);
extern s32 camCheck3d(s32 id);

void func_800bb5f8(u8 *eff, s32 a, s32 b);

void func_800bb5f8(u8 *eff, s32 a, s32 b)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 work[0x20];
    s32 d, c;
    *(u8 *)(wp + 0x3c) = 0;
    func_80063198(work);
    func_800631b8(work, a, b);
    func_80061eb8(work, 0, wp + 4, wp + 8, wp + 0xc, 0, &d, &c, 0.0f, 0.0f, 0, wp + 0x40, wp + 0x44);
    if ((*(f32 *)(wp + 0x44) == -90.0f || *(f32 *)(wp + 0x44) == 180.0f) && camCheck3d(5) == 0) {
        *(u8 *)(wp + 0x3c) = ((*(u8 *)(wp + 0x3c) ^ 1) != 0);
    }
    *(f32 *)(wp + 0x10) = 0.0f;
    *(f32 *)(wp + 0x14) = 0.0f;
}

} // extern "C"
