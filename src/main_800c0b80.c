#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(void *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800c0c78(s32 camId, void *param);
extern void func_800c115c(s32 camId, void *param);

void func_800c0b80(u8 *eff);

void func_800c0b80(u8 *eff)
{
    s32 rm;
    u8 *wp = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4U) {
        *(u16 *)(eff + 0) &= ~4U;
        *(u8 *)(wp + 0x21) = 1;
    }
    if (*(u8 *)(wp + 0x21) != 0) {
        *(f32 *)(wp + 0x24) -= (1.0f / 60.0f);
        if (*(f32 *)(wp + 0x24) <= 0.0f) {
            effDelete(eff);
            return;
        }
    }
    *(s32 *)(wp + 4) += 1;
    if (*(f32 *)(wp + 0x24) == 1.0f) {
        rm = 4;
    } else {
        rm = 10;
    }
    dispEntry(5, rm, dispCalcZ(wp + 8), (void *)func_800c0c78, eff);
    dispEntry(5, 10, dispCalcZ(wp + 8), (void *)func_800c115c, eff);
}

} // extern "C"
