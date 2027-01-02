#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_802351f4(u8 *npc);

void func_802351f4(u8 *npc)
{
    *(s32 *)(npc + 0x520) = 1;
    *(u32 *)(npcGetPartById(npc, 2) + 0x2c) |= 6U;
    *(u32 *)(npcGetPartById(npc, 1) + 0x2c) |= 6U;
}

} // extern "C"
