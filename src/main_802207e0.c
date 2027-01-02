#include <common.h>

extern "C" {

extern u8 lbl_804b7380[];
extern void spsndSFXOff(u32 sfxId);

void func_802207e0(u8 *npc, s32 mode);

void func_802207e0(u8 *npc, s32 mode)
{
    u8 *base = lbl_804b7380;

    *(u32 *)(npc + 8) &= ~0x800U;

    if (*(s32 *)(npc + 0x52c) != 0)
    {
        *(u8 **)(npc + 0x8c) = base + 0x210;
        if (*(u32 *)(npc + 0x10) & 3U)
        {
            *(u8 **)(npc + 0x8c) = base + 0x290;
        }
    }
    else if (*(s32 *)(npc + 0x544) != 0)
    {
        *(u8 **)(npc + 0x8c) = base + 0x100;
        if (*(u32 *)(npc + 0x10) & 3U)
        {
            *(u8 **)(npc + 0x8c) = base + 0x188;
        }
    }
    else
    {
        *(u8 **)(npc + 0x8c) = base;
        if (*(u32 *)(npc + 0x10) & 3U)
        {
            *(u8 **)(npc + 0x8c) = base + 0x80;
        }
    }

    if (mode != -2 && *(u32 *)(npc + 0x540) != 0xffffffffU)
    {
        spsndSFXOff(*(u32 *)(npc + 0x540));
        *(u32 *)(npc + 0x540) = 0xffffffffU;
    }
}

} // extern "C"
