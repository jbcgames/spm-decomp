#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
extern void PSVECSubtract(void *a, void *b, void *ab);
extern void PSMTXMultVecSR(f32 (*m)[4], void *src, void *dst);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80200d5c(u8 *evt, s32 isFirstCall);

s32 func_80200d5c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *m = marioGetPtr();
    f32 mtx[3][4];
    f32 vec[3];
    s32 dir;
    (void)isFirstCall;
    PSMTXRotRad(mtx, 'z', 0.01745329238474369f * -*(f32 *)(npc + 0x618));
    PSVECSubtract(m + 0x5c, npc + 0x2a0, vec);
    PSMTXMultVecSR(mtx, vec, vec);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        dir = (vec[0] > 0.0f) ? 1 : -1;
    } else {
        dir = (vec[2] > 0.0f) ? 1 : -1;
    }
    evtSetValue(evt, args[0], dir);
    return 2;
}

} // extern "C"
