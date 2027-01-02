#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

typedef struct Work801f5594 {
    u32 pad;
    Vec3Local pos[140];
} Work801f5594;

extern u8 * npcGetPartById(u8 * npc, s32 id);

s32 func_801f5594(u8 * evt, s32 isFirstCall);

s32 func_801f5594(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    Work801f5594 * work = *(Work801f5594 **)(npc + 0x510);
    s32 i;

    (void)isFirstCall;
    for (i = 1; i < 7; i++)
    {
        u8 * part = npcGetPartById(npc, i + 2);
        if (part != 0)
        {
            *(u32 *)(part + 0x30) &= ~0x80000000;
            *(u32 *)(part + 0x2c) &= ~0x10000006;
            *(u32 *)(part + 0x98) &= ~0x80;
        }
    }

    for (i = 0; i < 140; i++)
    {
        work->pos[i].x = *(f32 *)(npc + 0x2a0);
        work->pos[i].y = *(f32 *)(npc + 0x2a4);
        work->pos[i].z = *(f32 *)(npc + 0x2a8);
    }

    return 2;
}

} // extern "C"
