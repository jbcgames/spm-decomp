#include <common.h>

extern "C" {
typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef float Mtx34[3][4];
void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXScale(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void PSMTXMultVecSR(const Mtx34, const Vec*, Vec*);
f32 PSVECDotProduct(const Vec*, const Vec*);
void PSVECCrossProduct(const Vec*, const Vec*, Vec*);
void PSVECSubtract(const Vec*, const Vec*, Vec*);

extern const f32 lbl_805b4dd8;
extern const f32 lbl_805b4ddc;
extern const f32 lbl_805b4de0;
extern const f32 lbl_805b4de4;
f64 acos(f64);
f64 cos(f64);
f64 sin(f64);

void func_801fdf94(const Vec* a, const Vec* b, Vec* out, f32 maxAngle);

void func_801fdf94(const Vec* a, const Vec* b, Vec* out, f32 maxAngle) {
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        *out = *a;
        return;
    }
    f32 dot = PSVECDotProduct(a, b);
    if (lbl_805b4dd8 == dot || lbl_805b4ddc == dot || lbl_805b4de0 == dot || lbl_805b4de4 == dot) {
        *out = *a;
        return;
    }
    if (dot <= -1.0f) dot = -1.0f;
    if (dot >= 1.0f) {
        *out = *a;
        return;
    }
    f32 deg = 57.29578f * (f32)acos(dot);
    if (deg < 0.0f || deg > 180.0f) {
        *out = *a;
        return;
    }
    if (maxAngle >= deg) {
        *out = *b;
        return;
    }
    Vec axis;
    PSVECCrossProduct(a, b, &axis);
    f32 c = (f32)cos(0.017453292f * maxAngle);
    f32 s = (f32)sin(0.017453292f * maxAngle);
    f32 t = 1.0f - c;
    f32 x = axis.x, y = axis.y, z = axis.z;

    Mtx34 m;
    m[0][0] = t * (x * x) + c;
    m[0][1] = t * (x * y) - z * s;
    m[0][2] = t * (x * z) + y * s;
    m[0][3] = 0.0f;
    m[1][0] = t * (x * y) + z * s;
    m[1][1] = t * (y * y) + c;
    m[1][2] = t * (y * z) - x * s;
    m[1][3] = 0.0f;
    m[2][0] = t * (x * z) - y * s;
    m[2][1] = t * (y * z) + x * s;
    m[2][2] = t * (z * z) + c;
    m[2][3] = 0.0f;
    PSMTXMultVecSR(m, a, out);
}
}
