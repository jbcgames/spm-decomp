#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern f32 PSVecSquareMag(const Vec *v);
extern f32 PSVECDotProduct(const Vec *a, const Vec *b);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern f64 fabs(f64 x);
extern s32 lbl_8033f2f8[2];

s32 func_801f9b30(u8 *evt);

s32 func_801f9b30(u8 *evt) {
    s32 idxs[2];
    idxs[0] = lbl_8033f2f8[0];
    idxs[1] = lbl_8033f2f8[1];
    s32 res = 0;
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    for (u32 i = 0; i < 2U; i++) {
        u8 *other = *(u8 **)(npc + 0x510 + idxs[i] * 4);
        if (other == 0) {
            continue;
        }
        s32 ok;
        u32 flags = *(u32 *)(other + 8);
        if ((flags & 1) == 0) {
            ok = 0;
        } else if ((flags & 0xfffffffeU) != 0) {
            ok = 0;
        } else {
            s32 st = *(s32 *)(other + 0x2f8);
            if (st == 4 || st == 5) {
                ok = 0;
            } else {
                ok = (st != 12);
            }
        }
        if (ok == 0) {
            *(u8 **)(npc + 0x510 + idxs[i] * 4) = 0;
            continue;
        }
        f32 d;
        if (*(s32 *)(npc + 0x2ec) == 0) {
            d = (f32)fabs(*(f32 *)(npc + 0x2a0) - *(f32 *)(other + 0x2a0));
        } else {
            d = distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(other + 0x2a0), *(f32 *)(other + 0x2a8));
        }
        if (d > 20.0f) {
            continue;
        }
        Vec diff, vel;
        PSVECSubtract((const Vec *)(other + 0x2a0), (const Vec *)(npc + 0x2a0), &diff);
        PSVECSubtract((const Vec *)(other + 0x2a0), (const Vec *)(other + 0x2bc), &vel);
        if (0.0f == PSVecSquareMag(&vel)) {
            continue;
        }
        if (PSVECDotProduct(&diff, &vel) >= 0.0f) {
            continue;
        }
        *(u32 *)(other + 8) |= 0x80000000U;
        res = 1;
        *(u8 **)(npc + 0x510 + idxs[i] * 4) = 0;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
