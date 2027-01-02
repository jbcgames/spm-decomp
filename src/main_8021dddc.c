#include <common.h>

s32 func_8021dddc(u8 *a);
s32 func_8021dddc(u8 *a) {
    u8 *p = *(u8 **)(a + 0x510);
    if (p == 0) {
        return 1;
    }
    return *(s32 *)(p + 0x8c) == 0;
}
