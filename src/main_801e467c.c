#include <common.h>

s32 func_801e467c(u8 *p);
s32 func_801e467c(u8 *p) {
    s32 ret = 0;
    if (*(s32 *)(p + 0x2f8) != 3 && *(s32 *)(p + 0x4f4) != 0) {
        ret = 1;
    }
    return ret;
}
