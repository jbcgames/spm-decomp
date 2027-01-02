#include <common.h>

extern "C" {

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern s32 camCheck3d(s32 id);

void func_801e90c4(u8 ** arg);

void func_801e90c4(u8 ** arg)
{
    u8 * npc = *arg;
    u8 * p9 = npcGetPartById(npc, 9);
    u8 * p10 = npcGetPartById(npc, 10);
    u8 * p11 = npcGetPartById(npc, 11);
    u8 * p12 = npcGetPartById(npc, 12);

    *(f32 *)(p9 + 0xe8) = *(f32 *)(p9 + 0x20) * (f32)*(s32 *)(npc + 0x508);
    *(f32 *)(p9 + 0xec) = *(f32 *)(p9 + 0x24);
    *(f32 *)(p9 + 0xf0) = *(f32 *)(p9 + 0x28) * (f32)*(s32 *)(npc + 0x508);

    *(f32 *)(p10 + 0xe8) = *(f32 *)(p10 + 0x20) * (f32)*(s32 *)(npc + 0x508);
    *(f32 *)(p10 + 0xec) = *(f32 *)(p10 + 0x24);
    *(f32 *)(p10 + 0xf0) = *(f32 *)(p10 + 0x28) * (f32)*(s32 *)(npc + 0x508);

    *(f32 *)(p11 + 0xe8) = *(f32 *)(p11 + 0x20) * (f32)*(s32 *)(npc + 0x508);
    *(f32 *)(p11 + 0xec) = *(f32 *)(p11 + 0x24);
    *(f32 *)(p11 + 0xf0) = *(f32 *)(p11 + 0x28) * (f32)*(s32 *)(npc + 0x508);

    *(f32 *)(p12 + 0xe8) = *(f32 *)(p12 + 0x20) * (f32)*(s32 *)(npc + 0x508);
    *(f32 *)(p12 + 0xec) = *(f32 *)(p12 + 0x24);
    *(f32 *)(p12 + 0xf0) = *(f32 *)(p12 + 0x28) * (f32)*(s32 *)(npc + 0x508);

    if (camCheck3d(5) != 0)
    {
        *(f32 *)(p9 + 0xc8) = 90.0f;
        *(f32 *)(p10 + 0xc8) = -90.0f;
        *(f32 *)(p11 + 0xc8) = 90.0f;
        *(f32 *)(p12 + 0xc8) = -90.0f;
    }
    else
    {
        *(f32 *)(p9 + 0xc8) = 0.0f;
        *(f32 *)(p10 + 0xc8) = 180.0f;
        *(f32 *)(p11 + 0xc8) = 180.0f;
        *(f32 *)(p12 + 0xc8) = 0.0f;
    }
}

} // extern "C"
