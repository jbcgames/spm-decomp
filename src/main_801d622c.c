#include <common.h>

extern "C" {

extern u8 * npcIdToPtr(s32 id);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_801d622c(u8 * evt, s32 isFirstCall);

s32 func_801d622c(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * work = *(u8 **)(npc + 0x520);

    (void)isFirstCall;
    if (npcIdToPtr(*(s32 *)(npc + 0x510)) == 0)
    {
        return 2;
    }

    if (*(s32 *)(work + 0x48) == 0)
    {
        *(s32 *)(work + 0x48) = 10;
    }

    if (*(s32 *)(work + 0x48) == 10)
    {
        *(f32 *)(work + 0x0c) = *(f32 *)(work + 0x00);
        *(f32 *)(work + 0x10) = *(f32 *)(work + 0x04);
        *(f32 *)(work + 0x14) = *(f32 *)(work + 0x08);
        *(f32 *)(work + 0x18) = *(f32 *)(work + 0x00);
        *(f32 *)(work + 0x1c) = *(f32 *)(work + 0x04);
        *(f32 *)(work + 0x20) = *(f32 *)(work + 0x08);
        *(f32 *)(work + 0x24) = *(f32 *)(work + 0x00);
        *(f32 *)(work + 0x28) = *(f32 *)(work + 0x04);
        *(f32 *)(work + 0x2c) = *(f32 *)(work + 0x08);
        *(f32 *)(work + 0x30) = *(f32 *)(work + 0x00);
        *(f32 *)(work + 0x34) = *(f32 *)(work + 0x04);
        *(f32 *)(work + 0x38) = *(f32 *)(work + 0x08);
        *(f32 *)(work + 0x10) += *(f32 *)(work + 0x3c) / 2.0f;
        *(f32 *)(work + 0x1c) += *(f32 *)(work + 0x3c) / 2.0f;
        *(f32 *)(work + 0x28) -= *(f32 *)(work + 0x3c) / 2.0f;
        *(f32 *)(work + 0x34) -= *(f32 *)(work + 0x3c) / 2.0f;
        *(f32 *)(npc + 0x460) = 0.3f;
        *(f32 *)(npc + 0x450) = 0.0f;
        *(s32 *)(work + 0x48) = 11;
    }

    if (*(s32 *)(work + 0x48) == 11)
    {
        *(f32 *)(work + 0x44) = intplGetValue(0, (s32)(1000.0f * *(f32 *)(npc + 0x450)), (s32)(1000.0f * *(f32 *)(npc + 0x460)), 0.0f, 1.0f);
        if (*(s32 *)(work + 0x50) == 0)
        {
            *(f32 *)(work + 0x0c) = *(f32 *)(work + 0x00) - (*(f32 *)(work + 0x40) / 2.0f) * *(f32 *)(work + 0x44);
            *(f32 *)(work + 0x24) = *(f32 *)(work + 0x0c);
            *(f32 *)(work + 0x18) = *(f32 *)(work + 0x00) + (*(f32 *)(work + 0x40) / 2.0f) * *(f32 *)(work + 0x44);
            *(f32 *)(work + 0x30) = *(f32 *)(work + 0x18);
        }
        else
        {
            *(f32 *)(work + 0x14) = *(f32 *)(work + 0x08) - (*(f32 *)(work + 0x40) / 2.0f) * *(f32 *)(work + 0x44);
            *(f32 *)(work + 0x2c) = *(f32 *)(work + 0x14);
            *(f32 *)(work + 0x20) = *(f32 *)(work + 0x08) + (*(f32 *)(work + 0x40) / 2.0f) * *(f32 *)(work + 0x44);
            *(f32 *)(work + 0x38) = *(f32 *)(work + 0x20);
        }
        if (*(f32 *)(npc + 0x460) <= *(f32 *)(npc + 0x450))
        {
            *(s32 *)(work + 0x48) = 20;
        }
    }

    if (*(s32 *)(work + 0x48) == 20)
    {
        *(f32 *)(npc + 0x460) = 1.5f;
        *(f32 *)(npc + 0x450) = 0.0f;
        *(s32 *)(work + 0x48) = 21;
    }

    if (*(s32 *)(work + 0x48) == 21)
    {
        if (*(f32 *)(npc + 0x460) <= *(f32 *)(npc + 0x450))
        {
            *(s32 *)(work + 0x48) = 30;
        }
    }

    if (*(s32 *)(work + 0x48) == 30)
    {
        *(s32 *)(work + 0x4c) = 0;
        *(s32 *)(work + 0x48) = 31;
    }

    return 0;
}

} // extern "C"
