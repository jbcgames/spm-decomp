#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_80230e9c(u8 *npc);

void func_80230e9c(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);

    *(u32 *)(part + 0x30) |= 0x80000000U;
    *(u32 *)(part + 0x2c) |= 0x00800000U;
    *(u32 *)(npc + 0xc) |= 4U;
    *(u32 *)(npc + 0x88) &= ~0x80U;
}

} // extern "C"
