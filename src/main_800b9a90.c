#include <common.h>

s32 func_800b9a90(u8 *p);
s32 func_800b9a90(u8 *p) {
    u8 *d = *(u8 **)(p + 0xc);
    if (*(s32 *)(d + 0x28) == 1) {
        *(s32 *)(d + 0x28) += 1;
        return 1;
    }
    return 0;
}

void func_800b9ab8(u8 *p, s32 v);
void func_800b9ab8(u8 *p, s32 v) {
    *(s32 *)(*(u8 **)(p + 0xc) + 0x34) = v + 1;
}
