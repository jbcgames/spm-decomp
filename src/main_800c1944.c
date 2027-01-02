#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern void func_80061eb8(void *w, s32 a, void *x, void *y, void *z, s32 b, s32 *c, s32 *d, f32 e, f32 f, s32 g, void *h, void *i);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800c1a48(s32 camId, void *param);

void func_800c1944(u8 *eff);

void func_800c1944(u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 pos2[3];
    f32 pos[3];
    s32 c, d;
    f32 h, i;
    if (*(u16 *)(eff + 0) & 4U) {
        *(u16 *)(eff + 0) &= ~4U;
        effDelete(eff);
        return;
    }
    func_80061eb8(wp + 0x18, 0, wp + 0, wp + 4, wp + 8, 0, &c, &d, 0.0f, 0.0f, 0, &h, &i);
    *(s32 *)(wp + 0x10) += 1;
    *(f32 *)(wp + 0x38) += (1.0f / 30.0f);
    if (*(f32 *)(wp + 0x38) > 1.0f) {
        *(f32 *)(wp + 0x38) = 1.0f;
    }
    pos[0] = *(f32 *)(wp + 0);
    pos[1] = *(f32 *)(wp + 4);
    pos[2] = *(f32 *)(wp + 8);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800c1a48, eff);
}

} // extern "C"
