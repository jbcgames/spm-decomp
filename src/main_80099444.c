#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

extern f32 frand(f32 max);
extern void sincosf(f32 ang, f32 *s, f32 *c);
extern s32 irand(s32 max);
extern void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
extern void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);

void func_80099444(s32 frame, f32 *ox, f32 *oy, f32 *oz, f32 *vx, f32 *vy, f32 *vz, s32 *pFrame, s32 total);

void func_80099444(s32 frame, f32 *ox, f32 *oy, f32 *oz, f32 *vx, f32 *vy, f32 *vz, s32 *pFrame, s32 total) {
    *pFrame = frame;
    f32 ang = (frand(60.0f) - 90.0f) - 0.5f * 60.0f;
    f32 rad = 200.0f + frand(200.0f);
    f32 rem = (f32)((total - *pFrame) + 1);
    f32 ratio = rem / (f32)total;
    f32 s, c;
    sincosf(ang, &s, &c);
    Vec v = { 0.0f, 0.0f, 0.0f };
    v.x = ratio * (s * rad);
    v.y = ratio * (c * rad);
    Mtx m;
    PSMTXRotRad(m, 'x', 0.01745329238474369f * (f32)irand(0x168));
    PSMTXMultVec(m, &v, &v);
    *ox = v.x;
    *oy = v.y;
    *oz = v.z;
    *vx = -v.x / rem;
    *vy = -v.y / rem;
    *vz = -v.z / rem;
}

} // extern "C"
