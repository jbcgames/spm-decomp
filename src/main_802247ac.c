#include <common.h>

void func_802247ac(void *a, f32 *mn, f32 *mx);
void func_802247ac(void *a, f32 *mn, f32 *mx) {
    (void)a;
    mn[0] -= 10.0f; mx[0] += 10.0f;
    mn[1] -= 5.0f;  mx[1] += 15.0f;
    mn[2] -= 5.0f;  mx[2] += 5.0f;
}
