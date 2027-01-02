#include <common.h>

extern u8 *lbl_805ae8b0;

void func_800b697c(s32 flag);
void func_800b697c(s32 flag) {
    if (lbl_805ae8b0 != 0) {
        u8 *d = *(u8 **)(lbl_805ae8b0 + 0xc);
        if (flag != 0) {
            *(u8 *)(d + 0x10) = 0;
        } else {
            *(u8 *)(d + 0x10) = 1;
        }
    }
}
