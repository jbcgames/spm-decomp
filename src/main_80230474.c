#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_80230474(u8 *npc);

void func_80230474(u8 *npc)
{
    npcGetPartById(npc, 1);
    *(u32 *)(npc + 8) &= ~0x800U;
    *(s32 *)(npc + 0x524) = 0;
    *(f32 *)(npc + 0xb8) = 0.0f;
}

} // extern "C"
