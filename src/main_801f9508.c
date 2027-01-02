#include <common.h>

extern "C" {

extern void func_801cd124(u8 *npc);

void func_801f9508(u8 *npc);

void func_801f9508(u8 *npc)
{
    func_801cd124(npc);
    *(s32 *)(npc + 0x2f8) = 0xc;
}

} // extern "C"
