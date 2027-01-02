#include <common.h>

extern "C" {

extern const char lbl_8033de80[];
extern u8 * marioGetPtr(void);
extern s32 irand(s32 max);
extern void func_801ca1a4(u8 * npc, u8 * arg2);
extern void func_801ca238(u8 * npc, u8 * arg2);
extern void npcSetAnim(u8 * npc, s32 anim, s32 flag);
extern void spsndSFXOn_3D(const char * name, f32 * pos);

s32 func_801ef390(u8 * evt, s32 isFirstCall);

s32 func_801ef390(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * mario = marioGetPtr();

    if (isFirstCall != 0)
    {
        if (*(f32 *)(npc + 0x2a0) < *(f32 *)(mario + 0x5c))
        {
            *(s32 *)(npc + 0x518) = 100;
        }
        else
        {
            *(s32 *)(npc + 0x518) = -100;
        }
        *(s32 *)(npc + 0x51c) = 0;
        *(s32 *)(npc + 0x520) = irand(2000) + 100;
    }

    *(f32 *)(npc + 0x3f0) = (f32)*(s32 *)(npc + 0x518) * *(f32 *)(npc + 0x444);
    *(f32 *)(npc + 0x3f8) = (f32)*(s32 *)(npc + 0x51c) * *(f32 *)(npc + 0x444);

    if (*(s32 *)(npc + 0x40c) != 0)
    {
        if (*(s32 *)(npc + 0x520) > 0)
        {
            *(s32 *)(npc + 0x520) -= (s32)(1000.0f * *(f32 *)(npc + 0x444));
            if (*(s32 *)(npc + 0x520) <= 0)
            {
                *(f32 *)(npc + 0x3bc) = 200.0f + (f32)irand(200);
                *(f32 *)(npc + 0x470) = 0.8f;
                func_801ca1a4(npc, npc + 0x44);
                npcSetAnim(npc, 0x1a, 1);
                spsndSFXOn_3D(lbl_8033de80 + 0x61, (f32 *)(npc + 0x2a0));
            }
            else
            {
                func_801ca238(npc, npc + 0x44);
            }
        }
        else
        {
            *(s32 *)(npc + 0x520) = irand(2000) + 100;
            func_801ca238(npc, npc + 0x44);
        }
    }
    else
    {
        func_801ca1a4(npc, npc + 0x44);
        npcSetAnim(npc, 0x1a, 0);
    }

    if (*(s32 *)(npc + 0x408) != 0)
    {
        *(u32 *)(npc + 0x398) |= 1;
        *(s32 *)(npc + 0x524) = 1;
        return 0;
    }

    return (*(u32 *)(npc + 0x654) & 1) ? 0 : 2;
}

} // extern "C"
