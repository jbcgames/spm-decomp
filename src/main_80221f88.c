#include <common.h>

void func_80221f88(void *a, f32 *mn, f32 *mx);
void func_80221f88(void *a, f32 *mn, f32 *mx) {
    (void)a;
    mn[0] -= 3.0f; mx[0] += 3.0f;
    mn[1] -= 3.0f; mx[1] += 3.0f;
    mn[2] -= 3.0f; mx[2] += 3.0f;
}

void func_80221fd8(u8 *p);
void func_80221fd8(u8 *p) { *(u32 *)(p + 0x88) &= ~0x80U; }
