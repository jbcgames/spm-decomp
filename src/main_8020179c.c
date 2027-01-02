#include <common.h>

extern "C" {

extern void *marioGetPtr(void);

void func_8020179c(u8 *npc, s32 a, s32 b);

void func_8020179c(u8 *npc, s32 a, s32 b)
{
    marioGetPtr();
    if (a == 2 || a == 6)
    {
        if (b == 9 || b == 10 || b == 11 || b == 0x11)
        {
            *(u32 *)(npc + 0xc) |= 0x10U;
            *(s32 *)(npc + 0x510) = 3;
            *(s32 *)(npc + 0x514) = 1500;
        }
        else
        {
            *(s32 *)(npc + 0x510) = 2;
            *(s32 *)(npc + 0x514) = 1500;
        }
    }
}

} // extern "C"
