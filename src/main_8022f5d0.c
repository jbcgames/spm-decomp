#include <common.h>

extern "C" {

extern u8 * npcGetPartById(u8 * npc, s32 id);
extern u8 * animPoseGetAnimPosePtr(s32 id);
extern u64 animTimeGetTime(s32 id);

s32 func_8022f5d0(u8 * evt, s32 isFirstCall);

s32 func_8022f5d0(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * p8 = npcGetPartById(npc, 8);
    u8 * head;

    (void)isFirstCall;
    if ((*(u32 *)(npcGetPartById(npc, 2) + 0x98) & 0x80) == 0)
    {
        head = npcGetPartById(npc, 2) + 0x54;
    }
    else if ((*(u32 *)(npcGetPartById(npc, 3) + 0x98) & 0x80) == 0)
    {
        head = npcGetPartById(npc, 3) + 0x54;
    }
    else if ((*(u32 *)(npcGetPartById(npc, 4) + 0x98) & 0x80) == 0)
    {
        head = npcGetPartById(npc, 4) + 0x54;
    }
    else
    {
        return 2;
    }

    if (*(s32 *)(head + 0xc8) == 0x2d)
    {
        u8 * ap = animPoseGetAnimPosePtr(*(s32 *)(head + 0x00));
        u64 dt = animTimeGetTime(*(s32 *)(ap + 0xc)) - *(u64 *)(ap + 0x18);
        f32 t = ((f32)dt * 0.001f) / 0.2f;

        if (t < 1.0f)
        {
            f32 len = 20.0f;
            if (t < 5.0f / 12.0f)
            {
                len = 20.0f + (t * (300.0f - 20.0f)) / (5.0f / 12.0f);
            }
            else if (t > 8.0f / 12.0f && t < 11.0f / 12.0f)
            {
                len = 20.0f + (((11.0f / 12.0f) - t) * (300.0f - 20.0f)) / 0.25f;
            }
            else if (t >= 11.0f / 12.0f)
            {
            }
            else
            {
                len = 300.0f;
            }

            *(f32 *)(p8 + 0x20) = 0.5f * len;
            *(f32 *)(p8 + 0x24) = 8.0f;
            *(f32 *)(p8 + 0x3c) = len;
            *(u32 *)(p8 + 0x2c) &= ~6;
            return 0;
        }
        else
        {
            *(f32 *)(p8 + 0x20) = 2.5f;
            *(f32 *)(p8 + 0x24) = 8.0f;
            *(u32 *)(p8 + 0x2c) |= 6;
            return 2;
        }
    }

    *(u32 *)(p8 + 0x2c) |= 6;
    return 2;
}

} // extern "C"
