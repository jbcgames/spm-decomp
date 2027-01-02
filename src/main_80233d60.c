#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);
extern void PSMTXMultVec(void *m, void *src, void *dst);
extern void PSMTX44MultVec(void *m, void *src, void *dst);

s32 func_80233d60(u8 *evt, s32 isFirstCall);

s32 func_80233d60(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *cam;
    f32 v[3];
    (void)isFirstCall;
    marioGetPtr();
    cam = camGetPtr(5);
    PSMTXMultVec(cam + 0x54, npc + 0x2a0, v);
    PSMTX44MultVec(cam + 0x94, v, v);
    v[0] *= *(f32 *)(cam + 0x28) * 0.5f;
    v[1] *= *(f32 *)(cam + 0x2c) * 0.5f;
    v[0] += 304.0f - *(f32 *)(cam + 0x28) * 0.5f;
    v[1] += 240.0f - *(f32 *)(cam + 0x2c) * 0.5f;
    if (v[0] > 364.0f || v[0] < -364.0f) {
        return 2;
    }
    if (v[1] > 300.0f || v[1] < -300.0f) {
        return 2;
    }
    return 0;
}

} // extern "C"
