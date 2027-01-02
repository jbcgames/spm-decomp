#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern f32 reviseAngle(f32 angle);
extern s32 func_801fce94(u8 * work, u8 * npc);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void func_801e4540(f32 * a, f32 * b, f32 * outPitch, f32 * outYaw);
extern void func_801fd0e4(u8 * npc);

s32 func_801fe3a0(u8 * evt, s32 isFirstCall);

s32 func_801fe3a0(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * work = *(u8 **)(npc + 0x518);

    if (isFirstCall != 0)
    {
        *(s32 *)(work + 0x8) = 1;
        *(f32 *)(npc + 0x45c) = 3.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(f32 *)(work + 0x3658) = *(f32 *)(work + 0x365c);
    }

    *(f32 *)(work + 0x3654) -= 0.1f;
    if (*(f32 *)(work + 0x3654) <= *(f32 *)(work + 0x3658))
    {
        *(f32 *)(work + 0x3654) = *(f32 *)(work + 0x3658);
    }

    if (*(s32 *)(npc + 0x408) != 0 || *(s32 *)(npc + 0x410) != 0 || *(s32 *)(npc + 0x40c) != 0)
    {
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            *(f32 *)(work + 0x366c) = reviseAngle(180.0f + *(f32 *)(work + 0x366c) + (f32)(irand(10) - 5));
        }
        else
        {
            *(f32 *)(work + 0x3670) = reviseAngle(*(f32 *)(work + 0x3670) + (f32)(irand(120) - 60));
        }
    }
    else if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c))
    {
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            *(f32 *)(work + 0x366c) = reviseAngle(*(f32 *)(work + 0x366c) + (f32)(irand(120) - 60));
        }
        else
        {
            *(f32 *)(work + 0x366c) = reviseAngle(*(f32 *)(work + 0x366c) + (f32)(irand(120) - 60));
            *(f32 *)(work + 0x3670) = reviseAngle(*(f32 *)(work + 0x3670) + (f32)(irand(120) - 60));
        }
        *(f32 *)(npc + 0x44c) = 0.0f;
    }
    else if (func_801fce94(work, npc) != 0)
    {
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            *(f32 *)(work + 0x366c) = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2e0), *(f32 *)(npc + 0x2e4));
        }
        else
        {
            func_801e4540((f32 *)(npc + 0x2a0), (f32 *)(npc + 0x2e0), (f32 *)(work + 0x3670), (f32 *)(work + 0x366c));
        }
        *(f32 *)(npc + 0x44c) = 0.0f;
    }

    func_801fd0e4(npc);
    return 0;
}

} // extern "C"
