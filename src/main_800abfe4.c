#include <common.h>

s32 func_800abfe4(u8 *p);
s32 func_800abfe4(u8 *p) {
    u8 *d = *(u8 **)(p + 0xc);
    if (*(s32 *)(d + 0x14) == 1) {
        *(s32 *)(d + 0x14) += 1;
        return 1;
    }
    return 0;
}
