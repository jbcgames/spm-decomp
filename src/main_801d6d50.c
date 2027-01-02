#include <common.h>

void func_801d6d50(u8 *n, f32 *mn, f32 *mx);
void func_801d6d50(u8 *n, f32 *mn, f32 *mx) {
    if (*(s32 *)(n + 0x2f8) != 4) {
        return;
    }
    if (*(u32 *)(n + 0x46c) & 4U) {
        return;
    }
    mn[1] += 30.0f;
    mx[1] += 10.0f;
    if (mx[1] <= mn[1]) {
        mx[1] += 2.0f;
    }
}
