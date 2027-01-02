#include <common.h>

void func_800c75c8(u8 *eff, s32 idx);
void func_800c75c8(u8 *eff, s32 idx) {
    u8 *w = *(u8 **)(eff + 0xc);
    s32 i;
    if (*(s32 *)w != 8) {
        return;
    }
    if (idx <= 0) {
        return;
    }
    for (i = 0; i < *(s32 *)(eff + 8); i++, w += 0x58) {
        if (i == idx) {
            *(s32 *)(w + 0x38) = 0;
        }
    }
}
