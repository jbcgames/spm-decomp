#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);
extern s32 func_8021fce4(u8 *npc);
extern s32 func_8021fe30(u8 *npc);
extern s32 func_8021ff7c(u8 *npc);

void func_802201d8(u8 *part);

void func_802201d8(u8 *part)
{
    u8 *npc2;
    u8 *npc = *(u8 **)(part + 0x388);
    s32 val;

    func_801c2558(part);
    npc2 = *(u8 **)(part + 0x388);
    val = func_8021fce4(npc2);
    *(s32 *)(npc2 + 0x6f4) = val;
    *(s32 *)(part + 0x4c) = val;

    if (*(u32 *)(npc2 + 0x10) & 1U)
    {
        val = func_8021fe30(npc2);
        *(s32 *)(npc2 + 0x6f4) = val;
        *(s32 *)(part + 0x4c) = val;
    }
    else if (*(u32 *)(npc2 + 0x10) & 2U)
    {
        val = func_8021ff7c(npc2);
        *(s32 *)(npc2 + 0x6f4) = val;
        *(s32 *)(part + 0x4c) = val;
    }
    else if (*(s32 *)(npc2 + 0x548) != 0)
    {
        val = func_8021fe30(npc2);
        *(s32 *)(npc2 + 0x6f4) = val;
        *(s32 *)(part + 0x4c) = val;
    }

    if (*(s32 *)(npc + 0x49c) == 13)
    {
        *(u32 *)(part + 0x2c) |= 6U;
    }
    else if (*(s32 *)(npc + 0x544) == 0)
    {
        *(u32 *)(part + 0x98) |= 0x80U;
        if (*(u32 *)(npc + 0x10) & 3U)
        {
            *(u32 *)(part + 0x2c) |= 0x10000006U;
        }
        else
        {
            *(u32 *)(part + 0x2c) &= ~0x10000006U;
        }
    }
    else
    {
        *(u32 *)(part + 0x98) |= 0x80U;
        if (*(u32 *)(npc + 0x10) & 3U)
        {
            *(u32 *)(part + 0x2c) |= 0x10000006U;
        }
        else if (*(s32 *)(npc + 0x548) == 1)
        {
            *(u32 *)(part + 0x2c) |= 0x10000006U;
        }
        else
        {
            *(u32 *)(part + 0x2c) &= ~0x10000006U;
        }
    }
}

} // extern "C"
