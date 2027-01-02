#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

void func_8020e068(Vec *out, const Vec *p1, const Vec *p2, const u8 *plane);

void func_8020e068(Vec *out, const Vec *p1, const Vec *p2, const u8 *plane) {
    f32 nx = *(const f32 *)(plane + 0x24);
    f32 ny = *(const f32 *)(plane + 0x28);
    f32 nz = *(const f32 *)(plane + 0x2c);
    f32 d = *(const f32 *)(plane + 0x30);
    f32 num = 0.0f + (d + (nx * p2->x + ny * p2->y + nz * p2->z));
    f32 den = (0.0f + (nx * (-1.0f * p2->x) + ny * (-1.0f * p2->y) + nz * (-1.0f * p2->z))) + (nx * p1->x + ny * p1->y + nz * p1->z);
    f32 t = -num / den;
    if (p1->x == p2->x && p1->z == p2->z) {
        Vec v;
        v.x = p1->x;
        v.z = p1->z;
        v.y = -(d + (nx * p1->x + nz * p1->z)) / ny;
        *out = v;
    } else {
        f32 u = 1.0f - t;
        Vec v;
        v.x = p1->x * t + p2->x * u;
        v.y = p1->y * t + p2->y * u;
        v.z = p1->z * t + p2->z * u;
        *out = v;
    }
}

} // extern "C"
