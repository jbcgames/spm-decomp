#include <common.h>

extern "C" {

extern u16 * lbl_805aea00;
extern u8 lbl_80497a60[];
extern const char lbl_80341428[];
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void func_801b4fcc(u8 * part, f32 * pos);
extern s32 marioCheck3d(void);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 scale);
extern void spsndSFXOn_3D(const char * name, f32 * pos);
extern void func_800a7328(u8 * obj);
extern void func_800a7344(u8 * obj);

s32 func_8020a714(u8 * evt, s32 isFirstCall);

s32 func_8020a714(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    if (*lbl_805aea00 & 0x100)
    {
        f32 pos[3];
        u8 * part = npcGetPartById(npc, 2);
        *lbl_805aea00 &= ~0x100;
        *lbl_805aea00 |= 0x1;
        func_801b4fcc(part, pos);
        if (marioCheck3d() == 0)
        {
            func_800c7944(0, pos[0], pos[1], 50.0f + pos[2], 5.0f);
        }
        else
        {
            func_800c7944(0, pos[0], pos[1], pos[2], 5.0f);
        }
        spsndSFXOn_3D(lbl_80341428 + 0x6a, pos);
    }

    if (*lbl_805aea00 & 0x400)
    {
        *lbl_805aea00 &= ~0x400;
        *lbl_805aea00 |= 0x4;
    }

    if (*lbl_805aea00 & 0x200)
    {
        *lbl_805aea00 &= ~0x200;
        *lbl_805aea00 |= 0x2;
    }

    if (*lbl_805aea00 & 0x800)
    {
        u8 * part = npcGetPartById(npc, 6);
        *lbl_805aea00 &= ~0x800;
        *lbl_805aea00 |= 0x8;
        *(u8 **)(part + 0x9c) = lbl_80497a60;
        if (*(u8 **)(npc + 0x538) != 0)
        {
            func_800a7328(*(u8 **)(npc + 0x538));
        }
    }

    if (*lbl_805aea00 & 0x1000)
    {
        u8 * part = npcGetPartById(npc, 7);
        *lbl_805aea00 &= ~0x1000;
        *lbl_805aea00 |= 0x10;
        *(u8 **)(part + 0x9c) = lbl_80497a60;
        if (*(u8 **)(npc + 0x538) != 0)
        {
            func_800a7344(*(u8 **)(npc + 0x538));
        }
    }

    return 2;
}

} // extern "C"
