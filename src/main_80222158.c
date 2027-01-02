#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_80222158(u8 *npc);

void func_80222158(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    *(f32 *)(npc + 0x90) = 0.0f;
    *(f32 *)(part + 0x40) = 40.0f;
    *(f32 *)(part + 0x20) = 0.0f;
    *(u32 *)(part + 0x30) |= 4U;
}

} // extern "C"
