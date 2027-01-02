#include <common.h>

s32 func_8021428c(void *a, u16 *b);
s32 func_8021428c(void *a, u16 *b) {
    u16 v = *b;
    (void)a;
    if (v >= 0x1b) {
        return 3;
    }
    if (v != 1) {
        return 1;
    }
    return 4;
}
