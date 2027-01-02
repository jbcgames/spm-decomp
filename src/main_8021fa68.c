#include <common.h>

extern "C" {

extern void func_801cc644(u8 *npc, u8 *part);

void func_8021fa68(u8 *npc, u8 *part);

void func_8021fa68(u8 *npc, u8 *part)
{
    func_801cc644(npc, part);
    *(u32 *)(part + 0x2c) |= 6U;
    *(s32 *)(npc + 0x520) = 1;
}

} // extern "C"
