#include <common.h>

void func_801e8634(void *a, f32 *mn, f32 *mx);
void func_801e8634(void *a, f32 *mn, f32 *mx) {
    (void)a;
    mn[0] -= 15.0f; mx[0] += 15.0f;
    mn[1] -= 5.0f;  mx[1] += 20.0f;
    mn[2] -= 5.0f;  mx[2] += 5.0f;
}
