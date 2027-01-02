#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern f32 PSVecMag(const Vec *v);
extern void PSVECNormalize(const Vec *src, Vec *dst);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void func_801fdf94(const Vec *a, const Vec *b, Vec *out, f32 t);

f32 func_801fe218(u8 *npc);

f32 func_801fe218(u8 *npc) {
    u8 *mario = marioGetPtr();
    u8 *work = *(u8 **)(npc + 0x518);
    Vec cur = { 0.0f, 0.0f, 0.0f };
    if (*(f32 *)(npc + 0x444) <= 0.0f) {
        return *(f32 *)(work + 0x366c);
    }
    Vec dir;
    dir.x = *(f32 *)(mario + 0x5c);
    dir.y = *(f32 *)(mario + 0x60) + 20.0f;
    dir.z = *(f32 *)(mario + 0x64);
    PSVECSubtract(&dir, (const Vec *)(npc + 0x2a0), &dir);
    dir.z = 0.0f;
    if (PSVecMag(&dir) <= 0.0f) {
        return *(f32 *)(work + 0x366c);
    }
    PSVECNormalize(&dir, &dir);
    cur.x = 10.0f * (f32)sin(0.01745329238474369f * *(f32 *)(work + 0x366c));
    cur.y = 10.0f * (-(f32)cos(0.01745329238474369f * *(f32 *)(work + 0x366c)));
    if (PSVecMag(&cur) <= 0.0f) {
        return angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x60));
    }
    PSVECNormalize(&cur, &cur);
    Vec res;
    func_801fdf94(&cur, &dir, &res, 90.0f * *(f32 *)(npc + 0x444));
    return angleABf(0.0f, 0.0f, res.x, res.y);
}

} // extern "C"
