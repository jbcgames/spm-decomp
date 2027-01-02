#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);

void func_80233508(u8 *part);

void func_80233508(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);

    func_801c2558(part);
    if (*(s32 *)(npc + 0x510) == 0)
    {
        if (*(s32 *)(npc + 0x10c) != 0x1b)
        {
            *(u32 *)(part + 0x30) |= 4U;
        }
        else
        {
            *(u32 *)(part + 0x30) &= ~4U;
        }
    }
}

} // extern "C"
