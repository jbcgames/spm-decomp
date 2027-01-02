#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

typedef struct {
    u8 pad_00[0x10];
    Vec3Local hist[680]; // 0x10..0x1ff0
    f32 arr1[680];       // 0x1ff0..0x2a90
    f32 arr2[680];       // 0x2a90..0x3530
    f32 unk_3530;        // 0x3530
    f32 unk_3534;        // 0x3534
    s32 unk_3538;        // 0x3538
    s32 unk_353c;        // 0x353c
    s32 unk_3540;        // 0x3540
} WorkDD9C;

extern u8 * npcGetPartById(u8 * npc, s32 id);

s32 func_801fdd9c(u8 * evt);

s32 func_801fdd9c(u8 * evt)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    WorkDD9C * w = *(WorkDD9C **)(npc + 0x518);

    for (s32 i = 0; i < 680; i++)
    {
        w->hist[i].x = *(f32 *)(npc + 0x2a0);
        w->hist[i].y = *(f32 *)(npc + 0x2a4);
        w->hist[i].z = *(f32 *)(npc + 0x2a8);
        w->arr1[i] = 0.0f;
        w->arr2[i] = 0.0f;
    }

    for (s32 i = 2; i < 17; i++)
    {
        u8 * part = npcGetPartById(npc, i);
        *(f32 *)(part + 0x08) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(part + 0x0c) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(part + 0x10) = *(f32 *)(npc + 0x2a8);
        *(u32 *)(part + 0x30) &= ~0x80000000;
        *(u32 *)(part + 0x2c) &= ~6;
        *(u32 *)(part + 0x98) &= ~0x100;
    }

    w->unk_3534 = (f32)w->unk_3540;
    w->unk_3530 = 30.0f;
    w->unk_3538 = 0;
    w->unk_353c = 4;

    return 2;
}

} // extern "C"
