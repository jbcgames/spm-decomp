#include <common.h>

void func_800a8760(u8 *p, s32 v);
void func_800a8760(u8 *p, s32 v) {
    u8 *d = *(u8 **)(p + 0xc);
    if (v != 0) {
        *(s16 *)(d + 0x1e) = 1;
    } else {
        *(s16 *)(d + 0x1e) = 0;
    }
}
