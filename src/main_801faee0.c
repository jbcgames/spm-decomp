#include <common.h>

extern "C" {

typedef struct HitCheckLocal {
    u8 pad0[0x0c];
    f32 start[3];
    f32 dir[3];
    u8 pad1[0x18];
    f32 dist;
    u8 * npc;
} HitCheckLocal;

extern s32 func_801bcc8c(void);
extern s32 hitCheckVecFilter(HitCheckLocal * hc, void * filter);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);

s32 func_801faee0(u8 * evt, s32 isFirstCall);

s32 func_801faee0(u8 * evt, s32 isFirstCall)
{
    HitCheckLocal hc;
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    s32 ok = 1;

    (void)isFirstCall;
    {
        volatile f32 zero[3] = { 0.0f, 0.0f, 0.0f };
        hc.start[0] = *(f32 *)(npc + 0x2a0);
        hc.start[1] = *(f32 *)(npc + 0x2a4);
        hc.start[2] = *(f32 *)(npc + 0x2a8);
        hc.npc = npc;
        hc.dist = 40.0f;
        hc.dir[0] = zero[0];
        hc.dir[1] = zero[1];
        hc.dir[2] = zero[2];
    }

    if (*(s32 *)(npc + 0x2ec) == 0)
    {
        hc.dir[0] = (f32)*(s32 *)(npc + 0x508);
        hc.start[0] += (f32)(*(s32 *)(npc + 0x508) * 5);
    }
    else
    {
        hc.dir[2] = (f32)*(s32 *)(npc + 0x508);
        hc.start[2] += (f32)(*(s32 *)(npc + 0x508) * 5);
    }

    hc.start[1] += 39.0f;
    if (hitCheckVecFilter(&hc, (void *)func_801bcc8c) != 0)
    {
        ok = 0;
    }

    hc.start[1] = *(f32 *)(npc + 0x2a4) + 29.0f;
    if (hitCheckVecFilter(&hc, (void *)func_801bcc8c) != 0)
    {
        ok = 0;
    }

    hc.start[1] = *(f32 *)(npc + 0x2a4) + 19.0f;
    if (hitCheckVecFilter(&hc, (void *)func_801bcc8c) != 0)
    {
        ok = 0;
    }

    evtSetValue(evt, args[0], ok);
    return 2;
}

} // extern "C"
