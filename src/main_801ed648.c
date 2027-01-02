#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void func_801c018c(u8 * part, s32 a, s32 b);
extern void func_801e8f30(s32 a);

void func_801ed648(u8 * work);

void func_801ed648(u8 * work)
{
    u8 * npc = *(u8 **)(work + 0x00);
    u8 * p6 = npcGetPartById(npc, 6);
    u8 * p1 = npcGetPartById(npc, 1);
    u8 * p9 = npcGetPartById(npc, 9);
    u8 * p10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    if (*(s32 *)(work + 0x10) <= 0)
    {
        *(s32 *)(work + 0x10) = 1;
        func_801c018c(p1, 0x25, 1);
        func_801e8f30(0x25);
        Vec3Local v1 = { 45.0f, 45.0f, 45.0f };
        *(f32 *)(p9 + 0x3c) = v1.x;
        *(f32 *)(p9 + 0x40) = v1.y;
        *(f32 *)(p9 + 0x44) = v1.z;
        Vec3Local v2 = { 45.0f, 45.0f, 45.0f };
        *(f32 *)(p10 + 0x3c) = v2.x;
        *(f32 *)(p10 + 0x40) = v2.y;
        *(f32 *)(p10 + 0x44) = v2.z;
        *(s32 *)(p10 + 0x378) = 2;
        *(s32 *)(p9 + 0x378) = 2;
        func_801c018c(p6, 0, 0);
    }

    if (*(s32 *)(work + 0x10) == 1 && *(f32 *)(work + 0x0c) >= 0.13333334f)
    {
        *(s32 *)(work + 0x10) = 2;
    }

    if (*(f32 *)(work + 0x0c) >= 1.6f)
    {
        *(s32 *)(work + 0x10) = 99;
        *(s32 *)(work + 0x18) = 1;
    }

    {
        u8 * a1 = npcGetPartById(npc, 1);
        u8 * a2 = npcGetPartById(npc, 2);
        *(f32 *)(a2 + 0x20) = *(f32 *)(a1 + 0x20);
        *(f32 *)(a2 + 0x24) = *(f32 *)(a1 + 0x24);
        *(f32 *)(a2 + 0x28) = *(f32 *)(a1 + 0x28);
        *(f32 *)(a2 + 0x24) += 40.0f;

        u8 * a3 = npcGetPartById(npc, 3);
        *(f32 *)(a3 + 0x20) = *(f32 *)(a1 + 0x20);
        *(f32 *)(a3 + 0x24) = *(f32 *)(a1 + 0x24);
        *(f32 *)(a3 + 0x28) = *(f32 *)(a1 + 0x28);
        *(f32 *)(a3 + 0x24) += 20.0f;

        u8 * a4 = npcGetPartById(npc, 4);
        *(f32 *)(a4 + 0x20) = *(f32 *)(a1 + 0x20);
        *(f32 *)(a4 + 0x24) = *(f32 *)(a1 + 0x24);
        *(f32 *)(a4 + 0x28) = *(f32 *)(a1 + 0x28);

        u8 * a5 = npcGetPartById(npc, 5);
        *(f32 *)(a5 + 0x20) = *(f32 *)(a1 + 0x20);
        *(f32 *)(a5 + 0x24) = *(f32 *)(a1 + 0x24);
        *(f32 *)(a5 + 0x28) = *(f32 *)(a1 + 0x28);
        *(f32 *)(a5 + 0x24) += -20.0f;
    }
}

} // extern "C"
