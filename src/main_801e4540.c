#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f64 sqrt(f64 x);
extern f64 acos(f64 x);

s32 func_801e4540(const Vec *a, const Vec *b, f32 *out1, f32 *out2);

s32 func_801e4540(const Vec *a, const Vec *b, f32 *out1, f32 *out2) {
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 dz = b->z - a->z;
    f32 xy2 = dx * dx + dy * dy;
    f32 d2 = dz * dz + xy2;
    if (d2 == 0.0f) {
        return 0;
    }
    *out1 = 57.295780181884766f * (f32)acos(dz / (f32)sqrt(d2));
    *out2 = 90.0f;
    if (xy2 != 0.0f) {
        f32 xy = (f32)sqrt(xy2);
        f32 sgn = (dy < 0.0f) ? -1.0f : 1.0f;
        *out2 += 57.295780181884766f * (sgn * (f32)acos(dx / xy));
    }
    return 1;
}

} // extern "C"
