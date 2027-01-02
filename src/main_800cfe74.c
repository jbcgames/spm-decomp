#include <common.h>

void func_800cfe74(u8 *p, s32 v);
void func_800cfe74(u8 *p, s32 v) {
    u8 *d = *(u8 **)(p + 0xc);
    *(s32 *)d += v;
    if (*(s32 *)d >= 5) {
        *(s32 *)d = 4;
    }
}
