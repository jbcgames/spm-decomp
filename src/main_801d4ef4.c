#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern f32 PSVECMag(const Vec *v);
extern void PSVECNormalize(const Vec *src, Vec *unit);
extern void PSVECScale(const Vec *src, Vec *dst, f32 scale);

s32 func_801d4ef4(u8 *evt);

s32 func_801d4ef4(u8 *evt) {
    u8 *mario = marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    Vec v;
    PSVECSubtract((Vec *)(npc + 0x2a0), (Vec *)(npc + 0x2e0), &v);
    f32 dist = PSVECMag(&v);
    if (dist > 125.0f) {
        *(u32 *)(npc + 8) |= 0x8000;
    } else {
        *(u32 *)(npc + 8) &= ~0x8000;
    }
    if (*(u8 **)(mario + 0x3a4) == npc && *(s32 *)(mario + 0x3a8) == 1 && dist > 125.0f) {
        f32 d = dist - 125.0f;
        f32 lim = 300.0f * *(f32 *)(npc + 0x444);
        if (d > lim) {
            d = lim;
        }
        PSVECNormalize(&v, &v);
        PSVECScale(&v, &v, d);
        *(f32 *)(mario + 0x134) += -v.x;
        *(f32 *)(mario + 0x13c) += -v.z;
    }
    return 0;
}

} // extern "C"
