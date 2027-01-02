#include <common.h>

s32 func_800cead0(u8 *a0);

s32 func_800cead0(u8 *a0) {
    u8 *r3 = *(u8 **)(a0 + 0xc);
    s32 i;
    for (i = 0; i < 24; i++) {
        if (*(s32 *)(r3 + i * 0x48 + 0x80) != 100) {
            break;
        }
    }
    if ((u32)i >= 24U) {
        return 1;
    }
    return 0;
}
