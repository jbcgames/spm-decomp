#include <common.h>

extern u8 *lbl_805aea10;

s32 func_8022dc3c(void);
s32 func_8022dc3c(void) {
    *(u32 *)(lbl_805aea10 + 0x9a8) |= 4U;
    return 2;
}

s32 func_8022dc54(void);
s32 func_8022dc54(void) {
    *(u32 *)(lbl_805aea10 + 0x9a8) &= ~4U;
    return 2;
}
