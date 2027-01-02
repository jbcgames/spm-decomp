#include <common.h>

extern "C" {

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern s32 func_800ba430(s32 a);
extern void func_800ba550(s32 a, s32 b, u8 * c);

s32 func_801f346c(u8 * evt, s32 isFirstCall);

s32 func_801f346c(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * part = npcGetPartById(npc, 2);

    (void)isFirstCall;
    switch (*(s32 *)(part + 0x2a8))
    {
        case 1:
            *(s32 *)(part + 0x2a8) = 2;
            *(f32 *)(evt + 0x74) = 0.0f;
            *(f32 *)(evt + 0x78) = 0.1f;
            func_800ba550(func_800ba430(0), -1, npc + 0x24);
        case 2:
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x74) >= *(f32 *)(evt + 0x78))
            {
                *(s32 *)(part + 0x2ac) = 0xff;
                *(s32 *)(part + 0x2a8) = 3;
                *(f32 *)(evt + 0x74) = 0.0f;
                *(f32 *)(evt + 0x78) = 0.5f;
            }
            else
            {
                *(s32 *)(part + 0x2ac) = (u8)(255.0f * *(f32 *)(evt + 0x74) / *(f32 *)(evt + 0x78));
            }
            break;
        case 3:
            *(s32 *)(part + 0x2ac) = 0xff;
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x74) >= *(f32 *)(evt + 0x78))
            {
                *(s32 *)(part + 0x2a8) = 4;
                *(f32 *)(evt + 0x74) = 0.0f;
                *(f32 *)(evt + 0x78) = 0.75f;
            }
            break;
        case 4:
            *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(evt + 0x74) >= *(f32 *)(evt + 0x78))
            {
                *(s32 *)(part + 0x2ac) = 0;
                *(s32 *)(part + 0x2a8) = 0;
            }
            else
            {
                *(s32 *)(part + 0x2ac) = (u8)(255.0f * (*(f32 *)(evt + 0x78) - *(f32 *)(evt + 0x74)) / *(f32 *)(evt + 0x78));
            }
            break;
        default:
            if (part != 0)
            {
                *(s32 *)(part + 0x2ac) = 0;
                *(u8 *)(part + 0x10f) = 0;
            }
            return 2;
    }

    if (part != 0)
    {
        *(u8 *)(part + 0x10f) = (u8)*(s32 *)(part + 0x2ac);
    }

    return 0;
}

} // extern "C"
