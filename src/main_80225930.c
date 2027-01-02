#include <common.h>

void func_80225930(u8 *n);
void func_80225930(u8 *n) {
    s32 v = *(s32 *)(n + 0x514);
    s32 ok;
    if (v >= 1 && v < 10) {
        ok = 1;
    } else if (v >= 10 && v < 100) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        *(u32 *)(n + 8) |= 0x80000000U;
        *(s32 *)(n + 0x514) = 300;
    }
}
