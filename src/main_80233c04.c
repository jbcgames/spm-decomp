#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);

void func_80233c04(u8 *part);

void func_80233c04(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);

    func_801c2558(part);
    if (*(u16 *)part == 2)
    {
        if (*(s32 *)(npc + 0x538) == 1)
        {
            *(u32 *)(part + 0x2c) &= ~6U;
            *(u32 *)(part + 0x98) &= ~0x80U;
        }
        else
        {
            *(u32 *)(part + 0x2c) |= 6U;
            *(u32 *)(part + 0x98) |= 0x80U;
        }
    }
    else if (*(u16 *)part == 3)
    {
        if (*(s32 *)(npc + 0x538) == 2)
        {
            *(u32 *)(part + 0x2c) &= ~6U;
            *(u32 *)(part + 0x98) &= ~0x80U;
        }
        else
        {
            *(u32 *)(part + 0x2c) |= 6U;
            *(u32 *)(part + 0x98) |= 0x80U;
        }
    }
}

} // extern "C"
