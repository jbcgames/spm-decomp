#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern f32 func_801c38b4(u8 *npc);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern u8 *camGetPtr(s32 id);
extern f32 PSVECMag(const Vec *v);
extern void PSVECNormalize(const Vec *src, Vec *unit);

s32 func_80210b44(u8 *evt);

s32 func_80210b44(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    Vec v;
    v.x = *(f32 *)(mario + 0x5c);
    v.y = *(f32 *)(mario + 0x60);
    v.z = *(f32 *)(mario + 0x64);
    v.y -= 0.5f * func_801c38b4(npc);
    PSVECSubtract(&v, (Vec *)(npc + 0x2a0), &v);
    v.x = 0.0f;
    if (*(s32 *)(camGetPtr(5) + 0x158) == 1) {
        v.z = 0.0f;
    }
    if (PSVECMag(&v) > 0.0f) {
        PSVECNormalize(&v, &v);
        *(f32 *)(npc + 0x3f0) += 0.67f * (100.0f * v.x * *(f32 *)(npc + 0x444));
        *(f32 *)(npc + 0x3f4) += 0.67f * (100.0f * v.y * *(f32 *)(npc + 0x444));
        *(f32 *)(npc + 0x3f8) += 0.67f * (100.0f * v.z * *(f32 *)(npc + 0x444));
    }
    return 2;
}

} // extern "C"
