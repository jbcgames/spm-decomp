#include <common.h>

void func_80207aac(void *a, f32 *mn, f32 *mx);
void func_80207aac(void *a, f32 *mn, f32 *mx) {
    (void)a;
    mn[0] -= 5.0f; mx[0] += 5.0f;
    mn[1] -= 5.0f; mx[1] += 10.0f;
    mn[2] -= 5.0f; mx[2] += 5.0f;
}
