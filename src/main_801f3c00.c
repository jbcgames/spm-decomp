#include <common.h>

extern "C" {

extern u8 * marioGetPtr(void);
extern void PSVECSubtract(const f32 * a, const f32 * b, f32 * out);
extern f32 PSVecMag(const f32 * v);
extern void PSVECNormalize(const f32 * src, f32 * dst);
extern void PSVECScale(const f32 * src, f32 * dst, f32 scale);
extern void evtSetFloat(u8 * evt, s32 expr, f32 val);

s32 func_801f3c00(u8 * evt, s32 isFirstCall);

s32 func_801f3c00(u8 * evt, s32 isFirstCall)
{
    s32 * args = *(s32 **)(evt + 0x14);
    s32 a0 = args[0];
    s32 a1 = args[1];
    s32 a2 = args[2];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * mario = marioGetPtr();
    f32 diff[3];

    (void)isFirstCall;
    PSVECSubtract((const f32 *)(mario + 0x5c), (const f32 *)(npc + 0x2a0), diff);
    if (0.0f == PSVecMag(diff))
    {
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            evtSetFloat(evt, a0, *(f32 *)(npc + 0x2a0) + 320.0f * (f32)*(s32 *)(npc + 0x508));
            evtSetFloat(evt, a2, *(f32 *)(npc + 0x2a8));
        }
        else
        {
            evtSetFloat(evt, a0, *(f32 *)(npc + 0x2a0));
            evtSetFloat(evt, a2, *(f32 *)(npc + 0x2a8) + 320.0f * (f32)*(s32 *)(npc + 0x508));
        }
        evtSetFloat(evt, a1, *(f32 *)(npc + 0x2a4));
        return 2;
    }

    PSVECNormalize(diff, diff);
    if (*(s32 *)(npc + 0x2ec) == 0)
    {
        diff[2] = 0.0f;
    }
    if (0.0f == PSVecMag(diff))
    {
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            evtSetFloat(evt, a0, *(f32 *)(npc + 0x2a0) + 320.0f * (f32)*(s32 *)(npc + 0x508));
            evtSetFloat(evt, a2, *(f32 *)(npc + 0x2a8));
        }
        else
        {
            evtSetFloat(evt, a0, *(f32 *)(npc + 0x2a0));
            evtSetFloat(evt, a2, *(f32 *)(npc + 0x2a8) + 320.0f * (f32)*(s32 *)(npc + 0x508));
        }
        evtSetFloat(evt, a1, *(f32 *)(npc + 0x2a4));
        return 2;
    }

    PSVECScale(diff, diff, 320.0f);
    evtSetFloat(evt, a0, *(f32 *)(npc + 0x2a0) + diff[0]);
    evtSetFloat(evt, a1, *(f32 *)(npc + 0x2a4) + diff[1]);
    evtSetFloat(evt, a2, *(f32 *)(npc + 0x2a8) + diff[2]);
    return 2;
}

} // extern "C"
