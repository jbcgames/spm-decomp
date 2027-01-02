#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_801d9190(u8 *npc);

void func_801d9190(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 2);
    *(u32 *)(npc + 8) &= ~0x800U;
    *(f32 *)(part + 0xc4) = 0.0f;
    *(f32 *)(part + 0xcc) = 0.0f;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0x550) = 150.0f;
        *(f32 *)(npc + 0x55c) = 150.0f;
        *(f32 *)(npc + 0x554) = 75.0f;
        *(f32 *)(npc + 0x560) = 75.0f;
        *(f32 *)(npc + 0x558) = 20.0f;
        *(f32 *)(npc + 0x564) = 20.0f;
    } else {
        *(f32 *)(npc + 0x550) = 20.0f;
        *(f32 *)(npc + 0x55c) = 20.0f;
        *(f32 *)(npc + 0x554) = 75.0f;
        *(f32 *)(npc + 0x560) = 75.0f;
        *(f32 *)(npc + 0x558) = 150.0f;
        *(f32 *)(npc + 0x564) = 150.0f;
    }
}

} // extern "C"
