#include <common.h>

extern "C" {

extern void func_800631b8(u8 *p);
extern void func_80061eb8(u8 *a, s32 b, u8 *c, u8 *d, u8 *e, s32 f, f32 l, f32 m, s32 *g, s32 *h, s32 i, s32 *j, s32 *k);

void func_800a13f0(u8 *arg);

void func_800a13f0(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    s32 d, c, b, a;
    func_800631b8(wp + 0x34);
    func_80061eb8(wp + 0x34, 1, wp, wp + 4, wp + 8, 0, 0.0f, 0.5f, &d, &c, 0, &b, &a);
}

} // extern "C"
