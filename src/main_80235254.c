#include <common.h>

extern "C" {

extern const char lbl_80343c70[];
extern u8 * marioGetPtr(void);
extern u8 * func_800bef5c(s32 a, s32 b, f32 x, f32 y, f32 z, f32 scale);
extern void func_800bf1cc(u8 * eff, f32 angle);
extern s32 spsndSFXOn_3D(const char * name, f32 * pos);
extern void spsndSFXOff(s32 sfx);
extern void effSoftDelete(u8 * eff);
extern u8 * npcIdToPtr(s32 id);

s32 func_80235254(u8 * evt, s32 isFirstCall);

s32 func_80235254(u8 * evt, s32 isFirstCall)
{
    f32 pos[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * eff;

    (void)isFirstCall;
    marioGetPtr();
    if (*(s32 *)(npc + 0x518) == 0)
    {
        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            if (*(s32 *)(npc + 0x508) == -1)
            {
                pos[0] = (f32)(pos[0] + 35.0);
            }
            else
            {
                pos[0] = (f32)(pos[0] - 35.0);
            }
            pos[2] = (f32)(pos[2] + 5.0);
        }
        else
        {
            if (*(s32 *)(npc + 0x508) == -1)
            {
                pos[2] = (f32)(pos[2] + 35.0);
            }
            else
            {
                pos[2] = (f32)(pos[2] - 35.0);
            }
            pos[0] = (f32)(pos[0] - 2.0);
        }

        pos[1] += 8.0f;
        eff = func_800bef5c(0, 0, pos[0], pos[1], pos[2], 1.0f);
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            if (*(s32 *)(npc + 0x508) == -1)
            {
                func_800bf1cc(eff, 0.0f);
            }
            else
            {
                func_800bf1cc(eff, 180.0f);
            }
        }
        else
        {
            if (*(s32 *)(npc + 0x508) == -1)
            {
                func_800bf1cc(eff, 270.0f);
            }
            else
            {
                func_800bf1cc(eff, 90.0f);
            }
        }

        *(s32 *)(npc + 0x514) = spsndSFXOn_3D(lbl_80343c70 + 0x16, pos);
        *(u8 **)(npc + 0x510) = eff;
        *(f32 *)(npc + 0x45c) = 2.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(s32 *)(npc + 0x518) = 1;
    }

    eff = *(u8 **)(npc + 0x510);
    if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c))
    {
        effSoftDelete(eff);
        *(u8 **)(npc + 0x510) = 0;
        return 2;
    }

    if (*(s32 *)(npc + 0x51c) != 0)
    {
        effSoftDelete(eff);
        *(u8 **)(npc + 0x510) = 0;
        spsndSFXOff(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = -1;
        return 2;
    }

    if (npcIdToPtr(*(s32 *)(npc + 0x528)) == 0)
    {
        effSoftDelete(eff);
        *(u8 **)(npc + 0x510) = 0;
        spsndSFXOff(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = -1;
        return 2;
    }

    return 0;
}

} // extern "C"
