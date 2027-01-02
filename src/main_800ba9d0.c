#include <common.h>

extern "C" {

extern void func_80063198(void *w);
extern void func_800631ac(void *w);
extern void func_80061eb8(void *w, s32 a, void *x, void *y, void *z, s32 b, s32 *c, s32 *d, f32 e, f32 f, s32 g, void *h, void *i);
extern s32 camCheck3d(s32 id);
extern u8 *marioGetPtr(void);

void func_800ba9d0(u8 *eff);

void func_800ba9d0(u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 work[0x28];
    s32 b, a;
    *(u8 *)(wp + 0x38) = 0;
    func_80063198(work);
    func_800631ac(work);
    func_80061eb8(work, 0, wp + 4, wp + 8, wp + 0xc, 0, &b, &a, 0.0f, 0.0f, 0, wp + 0x3c, wp + 0x40);
    if ((*(f32 *)(wp + 0x40) == -90.0f || *(f32 *)(wp + 0x40) == 180.0f) && camCheck3d(5) == 0) {
        *(u8 *)(wp + 0x38) = ((*(u8 *)(wp + 0x38) ^ 1) != 0);
    }
    *(f32 *)(wp + 0x10) = 0.2f * *(f32 *)(marioGetPtr() + 0x194);
    *(f32 *)(wp + 0x14) = 1.5f;
}

} // extern "C"
