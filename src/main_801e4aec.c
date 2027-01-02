#include <common.h>

void func_801e4aec(u8 *p, s32 v);
void func_801e4aec(u8 *p, s32 v) {
    if (v == 2 || v < 2 || v >= 7) {
        return;
    }
    *(s32 *)(p + 0x514) = 0;
    *(s32 *)(p + 0x518) = 0;
    *(s32 *)(p + 0x51c) = 0;
}
