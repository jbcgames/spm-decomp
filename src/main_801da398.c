#include <common.h>

extern u8 lbl_80435808[];
extern u8 lbl_80435840[];

void func_801da398(u8 *n);
void func_801da398(u8 *n) {
    *(u8 **)(n + 0x8c) = lbl_80435808;
    if (*(u32 *)(n + 0x10) & 3U) {
        *(u8 **)(n + 0x8c) = lbl_80435840;
    }
}

s32 func_801da3c0(u8 *evt);
s32 func_801da3c0(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(u8 **)(n + 0x8c) = lbl_80435808;
    if (*(u32 *)(n + 0x10) & 3U) {
        *(u8 **)(n + 0x8c) = lbl_80435840;
    }
    return 2;
}
