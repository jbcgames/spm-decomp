#include <common.h>

extern "C" {

extern void func_801c2558(u8 *npc);

void func_801d6ef8(u8 *npc);

void func_801d6ef8(u8 *npc)
{
    func_801c2558(npc);
    *(u32 *)(npc + 0x98) |= 0x80U;
}

} // extern "C"
