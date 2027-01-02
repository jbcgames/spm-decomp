#include <common.h>

extern "C" {

extern void func_80063198(u8 *p);
extern void func_800631ac(u8 *p);
extern void func_80061eb8(u8 *a, s32 b, s32 *c, s32 *d, s32 *e, s32 f, f32 g, f32 h, s32 *i, s32 *j, s32 k, u8 *l, u8 *m);
extern s32 camCheck3d(s32 camId);

void func_800c9798(u8 *arg);

void func_800c9798(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    u8 buf[0x20];
    s32 a, b, c, d, e;
    *(s32 *)(wp + 0x40) = 1;
    *(u8 *)(wp + 0x4c) = 0;
    func_80063198(buf);
    func_800631ac(buf);
    func_80061eb8(buf, 0, &a, &b, &c, 0, 0.0f, 0.0f, &d, &e, 0, wp + 0x44, wp + 0x48);
    if (-90.0f == *(f32 *)(wp + 0x48) || 180.0f == *(f32 *)(wp + 0x48)) {
        if (camCheck3d(5) == 0) {
            *(u8 *)(wp + 0x4c) ^= 1U;
        }
    }
}

} // extern "C"
