#include <common.h>

extern void effDelete(u8 *eff);
extern void dispEntry(s32 camId, s32 mode, f32 order, void *cb, void *param);
extern void func_8024ec28(void);

void func_8024ebd4(u8 *eff);
void func_8024ebd4(u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    if (*(u16 *)eff & 4) {
        *(u16 *)eff &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(w + 0xc) > *(s32 *)(w + 0x10)) {
        effDelete(eff);
        return;
    }
    *(s32 *)(w + 0xc) += 1;
    dispEntry(0xb, 4, 800.0f, (void *)func_8024ec28, eff);
}
