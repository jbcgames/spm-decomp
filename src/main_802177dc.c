#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);

void func_802177dc(u8 *part);

void func_802177dc(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);

    func_801c2558(part);
    *(u32 *)(part + 0x2c) |= 6U;
    if (*(s32 *)(npc + 0x534) == 0)
    {
        if (*(s32 *)(npc + 0x10c) == 0x1a)
        {
            *(u32 *)(part + 0x2c) &= ~6U;
        }
        else if (*(s32 *)(npc + 0x10c) == 0x1b)
        {
            *(u32 *)(part + 0x2c) &= ~6U;
        }
    }
}

} // extern "C"
