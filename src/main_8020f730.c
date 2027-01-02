#include <common.h>

extern "C" {

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern f32 intplGetValue(s32 mode, f32 min, f32 max, s32 step, s32 steps);

s32 func_8020f730(u8 * evt, s32 isFirstCall);

s32 func_8020f730(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * part8 = npcGetPartById(npc, 8);
    u8 * part9 = npcGetPartById(npc, 9);

    if (isFirstCall != 0)
    {
        *(f32 *)(evt + 0x74) = 0.0f;
        *(f32 *)(evt + 0x78) = 1.0f;
        *(f32 *)(evt + 0x98) = *(f32 *)(part8 + 0x20);
        *(f32 *)(evt + 0x9c) = *(f32 *)(part8 + 0x24);
        *(f32 *)(evt + 0xa0) = *(f32 *)(part8 + 0x28);
        *(f32 *)(evt + 0xa4) = *(f32 *)(part9 + 0x20);
        *(f32 *)(evt + 0xa8) = *(f32 *)(part9 + 0x24);
        *(f32 *)(evt + 0xac) = *(f32 *)(part9 + 0x28);
    }

    *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
    if (*(f32 *)(evt + 0x74) < *(f32 *)(evt + 0x78))
    {
        *(f32 *)(part8 + 0x20) = intplGetValue(0xb, *(f32 *)(evt + 0x98), -50.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        *(f32 *)(part8 + 0x24) = intplGetValue(0xb, *(f32 *)(evt + 0x9c), 30.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        *(f32 *)(part8 + 0x28) = intplGetValue(0xb, *(f32 *)(evt + 0xa0), -100.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        *(f32 *)(part9 + 0x20) = intplGetValue(0xb, *(f32 *)(evt + 0xa4), -50.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        *(f32 *)(part9 + 0x24) = intplGetValue(0xb, *(f32 *)(evt + 0xa8), 80.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        *(f32 *)(part9 + 0x28) = intplGetValue(0xb, *(f32 *)(evt + 0xac), 100.0f,
            (s32)(1024.0f * *(f32 *)(evt + 0x74)), (s32)(1024.0f * *(f32 *)(evt + 0x78)));
        return 0;
    }

    *(f32 *)(part8 + 0x20) = -50.0f;
    *(f32 *)(part8 + 0x24) = 30.0f;
    *(f32 *)(part8 + 0x28) = -100.0f;
    *(f32 *)(part9 + 0x20) = -50.0f;
    *(f32 *)(part9 + 0x24) = 80.0f;
    *(f32 *)(part9 + 0x28) = 100.0f;
    return 2;
}

} // extern "C"
