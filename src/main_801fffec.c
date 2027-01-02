#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 * npcGetPartById(u8 * npc, s32 id);

void func_801fffec(u8 * npc, s32 arg2);

void func_801fffec(u8 * npc, s32 arg2)
{
    u8 * p;
    s32 i;

    {
        Vec3Local z = { 0.0f, 0.0f, 0.0f };
        p = npcGetPartById(npc, 4);
        *(Vec3Local *)(p + 0xc4) = z;
    }
    {
        Vec3Local z = { 0.0f, 0.0f, 0.0f };
        p = npcGetPartById(npc, 2);
        *(Vec3Local *)(p + 0xc4) = z;
    }
    for (i = 5; i < 11; i++)
    {
        Vec3Local z = { 0.0f, 0.0f, 0.0f };
        p = npcGetPartById(npc, i);
        *(Vec3Local *)(p + 0xc4) = z;
    }

    if (arg2 == 4 && (*(s32 *)(npc + 0x510) == 0 || *(s32 *)(npc + 0x510) == 3))
    {
        u8 * p2;
        u8 * p4;
        *(s32 *)(npc + 0x514) = 0;
        for (i = 5; i < 11; i++)
        {
            p = npcGetPartById(npc, i);
            *(u32 *)(p + 0x98) |= 0x80;
            *(u32 *)(p + 0x2c) |= 6;
        }
        p2 = npcGetPartById(npc, 2);
        *(u32 *)(p2 + 0x98) |= 0x80;
        *(u32 *)(p2 + 0x2c) |= 6;
        *(f32 *)(p2 + 0x20) = 18.0f;
        *(f32 *)(p2 + 0x24) = 22.800003f;
        p4 = npcGetPartById(npc, 4);
        *(f32 *)(p4 + 0x20) = *(f32 *)(p2 + 0x20) - 18.0f;
        *(f32 *)(p4 + 0x24) = *(f32 *)(p2 + 0x24) - -12.0f;
    }
}

} // extern "C"
