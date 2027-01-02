#include <common.h>

extern "C" {

typedef struct HitCheckLocal {
    u8 pad0[0x0c];
    f32 start[3];
    f32 dir[3];
    u8 pad1[0x18];
    f32 dist;
    u8 * npc;
    u8 pad2[0x04];
} HitCheckLocal;

extern s32 evtGetValue(u8 * evt, s32 expr);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSMTXMultVecSR(f32 mtx[3][4], f32 src[3], f32 dst[3]);
extern s32 func_801bcc8c(void);
extern s32 hitCheckVecFilter(HitCheckLocal * hc, void * filter);

s32 func_801d93a8(u8 * evt, s32 isFirstCall);

s32 func_801d93a8(u8 * evt, s32 isFirstCall)
{
    HitCheckLocal hc;
    f32 mtx[3][4];
    f32 off[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    s32 * args = *(s32 **)(evt + 0x14);

    (void)isFirstCall;
    off[0] = (f32)evtGetValue(evt, args[0]);
    off[1] = (f32)evtGetValue(evt, args[1]);
    off[2] = (f32)evtGetValue(evt, args[2]);

    PSMTXRotRad(mtx, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
    PSMTXMultVecSR(mtx, off, off);

    {
        volatile f32 zero[3] = { 0.0f, 0.0f, 0.0f };
        hc.start[0] = *(f32 *)(npc + 0x2a0) + off[0];
        hc.start[1] = *(f32 *)(npc + 0x2a4) + off[1];
        hc.start[2] = *(f32 *)(npc + 0x2a8) + off[2];
        hc.dist = 5.0f;
        hc.dir[0] = zero[0];
        hc.dir[1] = zero[1];
        hc.dir[2] = zero[2];
    }
    hc.npc = npc;

    if (0.0f == *(f32 *)(npc + 0x618))
    {
        hc.start[1] += 1.0f;
        hc.dir[1] -= 1.0f;
    }
    else if (180.0f == *(f32 *)(npc + 0x618))
    {
        hc.start[1] -= 1.0f;
        hc.dir[1] += 1.0f;
    }
    else if (90.0f == *(f32 *)(npc + 0x618))
    {
        hc.start[0] -= 1.0f;
        hc.dir[0] += 1.0f;
    }
    else if (270.0f == *(f32 *)(npc + 0x618))
    {
        hc.start[0] += 1.0f;
        hc.dir[0] -= 1.0f;
    }

    if (hitCheckVecFilter(&hc, (void *)func_801bcc8c) != 0)
    {
        evtSetValue(evt, args[3], 0);
    }
    else
    {
        evtSetValue(evt, args[3], 1);
    }

    return 2;
}

} // extern "C"
