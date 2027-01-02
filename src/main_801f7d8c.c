#include <common.h>

extern "C" {

extern void hitGetMapEntryBbox(s32 id, f32 * minOut, f32 * maxOut);
extern f32 frand(f32 max);

s32 func_801f7d8c(u8 * evt, s32 isFirstCall);

s32 func_801f7d8c(u8 * evt, s32 isFirstCall)
{
    f32 bmin[3];
    f32 bmax[3];
    u8 * npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    hitGetMapEntryBbox(0, bmin, bmax);
    bmin[0] += 10.0f;
    bmin[2] += 10.0f;
    bmax[0] -= 10.0f;
    bmax[1] -= 10.0f;
    bmax[2] -= 10.0f;
    bmin[1] += 35.0f;

    *(f32 *)(npc + 0x3b4) = 90.0f;
    *(f32 *)(npc + 0x3b8) = 40.0f;

    *(f32 *)(npc + 0x528) = *(f32 *)(npc + 0x2e0) - 150.0f;
    *(f32 *)(npc + 0x52c) = 150.0f + *(f32 *)(npc + 0x2e0);
    *(f32 *)(npc + 0x530) = 100.0f + *(f32 *)(npc + 0x2e4);
    *(f32 *)(npc + 0x534) = *(f32 *)(npc + 0x2e4) - 100.0f;
    *(f32 *)(npc + 0x538) = 100.0f + *(f32 *)(npc + 0x2e8);
    *(f32 *)(npc + 0x53c) = *(f32 *)(npc + 0x2e8) - 100.0f;

    if (*(f32 *)(npc + 0x528) < bmin[0])
    {
        *(f32 *)(npc + 0x528) = bmin[0];
    }
    if (*(f32 *)(npc + 0x52c) > bmax[0])
    {
        *(f32 *)(npc + 0x52c) = bmax[0];
    }
    if (*(f32 *)(npc + 0x534) < bmin[1])
    {
        *(f32 *)(npc + 0x534) = bmin[1];
    }
    if (*(f32 *)(npc + 0x530) > bmax[1])
    {
        *(f32 *)(npc + 0x530) = bmax[1];
    }
    if (*(f32 *)(npc + 0x53c) < bmin[2])
    {
        *(f32 *)(npc + 0x53c) = bmin[2];
    }
    if (*(f32 *)(npc + 0x538) > bmax[2])
    {
        *(f32 *)(npc + 0x538) = bmax[2];
    }

    *(f32 *)(npc + 0x5a0) = 10.0f;
    *(s32 *)(npc + 0x5a4) = 0x5dc;
    *(f32 *)(npc + 0x5a8) = 0.0f;
    *(s32 *)(npc + 0x59c) = 1;
    *(f32 *)(npc + 0x460) = 3.0f + frand(3.0f);
    *(f32 *)(npc + 0x450) = 0.0f;
    *(s32 *)(npc + 0x540) = -1;
    *(s32 *)(evt + 0xc0) = 1;
    return 2;
}

} // extern "C"
