#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void effDelete(u8 *eff);
extern f32 dispCalcZ(struct Vec3 *pos);
extern void dispEntry(s32 a, s32 b, void *cb, u8 *eff, f32 z);
extern void func_800b7870(s32 a, u8 *eff);

void func_800b77c0(u8 *eff);

void func_800b77c0(u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4U) {
        *(u16 *)(eff + 0) &= ~4U;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(wp + 0x14) > *(s32 *)(wp + 0x1c)) {
        effDelete(eff);
        return;
    }
    *(s32 *)(wp + 0x14) += *(s32 *)(wp + 0x18);
    {
        struct Vec3 p2;
        struct Vec3 p1;
        p1.x = *(f32 *)(wp + 0);
        p1.y = *(f32 *)(wp + 4);
        p1.z = *(f32 *)(wp + 8);
        p2 = p1;
        dispEntry(9, 10, (void *)func_800b7870, eff, dispCalcZ(&p2));
    }
}

} // extern "C"
