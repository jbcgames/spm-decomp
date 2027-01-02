#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void PSVECSubtract(void *a, void *b, void *ab);
extern f32 PSVecMag(void *v);
extern void PSVECNormalize(void *src, void *dst);
extern void PSVECScale(void *src, void *dst, f32 s);

s32 func_801fcda8(u8 *evt, s32 isFirstCall);

s32 func_801fcda8(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(u8 **)(m + 0x3a4) == npc && *(s32 *)(m + 0x3a8) == 1) {
        f32 diff[3];
        f32 mag;
        PSVECSubtract(npc + 0x2a0, npc + 0x2e0, diff);
        mag = PSVecMag(diff);
        if (mag > 80.0f) {
            f32 d = mag - 80.0f;
            f32 limit = 300.0f * *(f32 *)(npc + 0x444);
            if (d > limit) {
                d = limit;
            }
            PSVECNormalize(diff, diff);
            PSVECScale(diff, diff, d);
            *(f32 *)(m + 0x134) += -diff[0];
            *(f32 *)(m + 0x13c) += -diff[2];
        }
    }
    return 2;
}

} // extern "C"
