#include <common.h>

extern u8 lbl_804e3700[];
extern u8 lbl_804e3780[];

void func_80236688(u8 *n);
void func_80236688(u8 *n) {
    *(u8 **)(n + 0x8c) = lbl_804e3700;
    if (*(u32 *)(n + 0x10) & 3U) {
        *(u8 **)(n + 0x8c) = lbl_804e3780;
    }
}

s32 func_802366b0(u8 *evt);
s32 func_802366b0(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(u8 **)(n + 0x8c) = lbl_804e3700;
    if (*(u32 *)(n + 0x10) & 3U) {
        *(u8 **)(n + 0x8c) = lbl_804e3780;
    }
    return 2;
}
