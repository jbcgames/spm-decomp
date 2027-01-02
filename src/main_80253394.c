#include <common.h>

extern void effDelete(u8 *eff);
extern void dispEntry(s32 camId, s32 mode, f32 order, void *cb, void *param);
extern void func_8025340c(void);

void func_80253394(u8 *eff);
void func_80253394(u8 *eff) {
    *(s32 *)(*(u8 **)(eff + 0xc) + 0x5c) = 1;
}

void func_802533a4(u8 *eff);
void func_802533a4(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    if (*(u16 *)eff & 4) {
        *(u16 *)eff &= ~4;
        effDelete(eff);
        return;
    }
    *(s32 *)(w + 0x14) += 1;
    *(s32 *)(w + 0x34) += 1;
    if (*(s32 *)(w + 0x5c) == 1) {
        *(s32 *)(w + 0x3c) += 1;
    }
    dispEntry(0xb, 4, 800.0f, (void *)func_8025340c, eff);
}
