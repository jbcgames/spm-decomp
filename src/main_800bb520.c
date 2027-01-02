#include <common.h>

extern "C" {

extern void func_80063198(u8 *p);
extern void func_800631ac(u8 *p);
extern void func_80061eb8(u8 *a, s32 b, u8 *c, u8 *d, u8 *e, s32 f, f32 g, f32 h, s32 *i, s32 *j, s32 k, u8 *l, u8 *m);
extern s32 camCheck3d(s32 camId);

void func_800bb520(u8 *arg);

void func_800bb520(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    u8 buf[0x28];
    s32 a, b;
    *(u8 *)(wp + 0x3c) = 0;
    func_80063198(buf);
    func_800631ac(buf);
    func_80061eb8(buf, 0, wp + 4, wp + 8, wp + 0xc, 0, 0.0f, 0.0f, &a, &b, 0, wp + 0x40, wp + 0x44);
    if (-90.0f == *(f32 *)(wp + 0x44) || 180.0f == *(f32 *)(wp + 0x44)) {
        if (camCheck3d(5) == 0) {
            *(u8 *)(wp + 0x3c) = (*(u8 *)(wp + 0x3c) == 0);
        }
    }
    *(f32 *)(wp + 0x10) = 0.0f;
    *(f32 *)(wp + 0x14) = 0.0f;
}

} // extern "C"
