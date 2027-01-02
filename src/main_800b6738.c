#include <common.h>

extern u8 *lbl_805ae8b0;

void func_800b6738(void);
void func_800b6738(void) {
    if (lbl_805ae8b0 != 0) {
        *(u8 *)(*(u8 **)(lbl_805ae8b0 + 0xc) + 0x930) = 1;
    }
}

s32 func_800b6754(void);
s32 func_800b6754(void) {
    if (lbl_805ae8b0 != 0) {
        return *(s32 *)(*(u8 **)(lbl_805ae8b0 + 0xc)) + 1;
    }
    return 0;
}
