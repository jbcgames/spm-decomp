#include <common.h>

void func_801f3410(void *a, f32 *mn, f32 *mx);
void func_801f3410(void *a, f32 *mn, f32 *mx) {
    (void)a;
    mn[0] -= 45.0f; mx[0] += 45.0f;
    mn[1] -= 15.0f; mx[1] += 35.0f;
    mn[2] -= 5.0f;  mx[2] += 5.0f;
}
