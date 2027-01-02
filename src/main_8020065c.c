#include <common.h>

extern "C" {

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_8020065c(u8 * evt, s32 isFirstCall);

s32 func_8020065c(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * p2 = npcGetPartById(npc, 2);
    u8 * p4 = npcGetPartById(npc, 4);
    s32 active;

    if (isFirstCall != 0)
    {
        *(s8 *)(evt + 0xd) = 10;
        *(s32 *)(npc + 0x514) = 3;
        *(f32 *)(evt + 0x74) = 0.0f;
    }

    active = 1;
    switch (*(s8 *)(evt + 0xd))
    {
        case 10:
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x74) >= 0.5f)
            {
                *(f32 *)(evt + 0x74) = 0.5f;
                (*(s8 *)(evt + 0xd))++;
            }
            *(f32 *)(p2 + 0x20) = 32.4f + intplGetValue(5, (s32)(1024.0f * *(f32 *)(evt + 0x74)), 0x200, 0.0f, 80.0f);
            *(f32 *)(p2 + 0x24) = intplGetValue(5, (s32)(1024.0f * *(f32 *)(evt + 0x74)), 0x200, 84.0f, -12.0f);
            break;
        case 11:
            (*(s8 *)(evt + 0xd))++;
            *(f32 *)(evt + 0x74) = 0.0f;
        case 12:
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            *(f32 *)(p2 + 0x20) = 112.4f;
            if (*(f32 *)(evt + 0x74) > 0.5f)
            {
                *(f32 *)(evt + 0x74) = 0.0f;
                (*(s8 *)(evt + 0xd))++;
            }
            break;
        case 13:
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x74) >= 0.5f)
            {
                *(f32 *)(evt + 0x74) = 0.5f;
                active = 0;
            }
            *(f32 *)(p2 + 0x20) = 32.4f + intplGetValue(2, (s32)(1024.0f * *(f32 *)(evt + 0x74)), 0x200, 80.0f, 0.0f);
            *(f32 *)(p2 + 0x24) = intplGetValue(2, (s32)(1024.0f * *(f32 *)(evt + 0x74)), 0x200, -12.0f, 84.0f);
            break;
    }

    *(f32 *)(p4 + 0x20) = *(f32 *)(p2 + 0x20) - 18.0f;
    *(f32 *)(p4 + 0x24) = *(f32 *)(p2 + 0x24) - -12.0f;
    return active ? 0 : 2;
}

} // extern "C"
