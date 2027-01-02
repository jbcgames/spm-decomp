#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

extern u8 *camGetPtr(s32 id);
extern void sincosf(f32 x, f32 *s, f32 *c);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);

void func_800c7610(u8 *eff, Vec *out);

void func_800c7610(u8 *eff, Vec *out) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 rnd;
    if ((270.0f - *(f32 *)(data + 0x44)) + *(f32 *)(camGetPtr(5) + 0x180) >= 0.0f) {
        rnd = 0.5f;
    } else {
        rnd = -0.5f;
    }
    f32 a = (270.0f - *(f32 *)(data + 0x44)) + *(f32 *)(camGetPtr(5) + 0x180);
    f32 s, c;
    sincosf((f32)(s32)(1000.0f * a + rnd) / 1000.0f, &s, &c);
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.x = s;
    v.z = c;
    out->x = s;
    out->y = v.y;
    out->z = c;
    Mtx mtx;
    PSMTXRotRad(mtx, 'z', 0.01745329238474369f * *(f32 *)(data + 0x48));
    PSMTXMultVec(mtx, out, out);
}

} // extern "C"
