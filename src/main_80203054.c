#include <common.h>

extern "C" {

extern void func_801ccf74(u8 *npc);

void func_80203054(u8 *npc);

void func_80203054(u8 *npc)
{
    func_801ccf74(npc);
    *(s32 *)(npc + 0x510) = 1;
    *(s32 *)(npc + 0x2f8) = 0xc;
}

} // extern "C"
