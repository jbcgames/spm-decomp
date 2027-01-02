#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

void func_80233b00(u8 *npc);

void func_80233b00(u8 *npc)
{
    u8 *other;
    *(u32 *)(npc + 8) &= ~0x800U;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0x550) = 90.0f;
        *(f32 *)(npc + 0x55c) = 90.0f;
        *(f32 *)(npc + 0x554) = 80.0f;
        *(f32 *)(npc + 0x560) = 80.0f;
        *(f32 *)(npc + 0x558) = 20.0f;
        *(f32 *)(npc + 0x564) = 20.0f;
    } else {
        *(f32 *)(npc + 0x550) = 20.0f;
        *(f32 *)(npc + 0x55c) = 20.0f;
        *(f32 *)(npc + 0x554) = 80.0f;
        *(f32 *)(npc + 0x560) = 80.0f;
        *(f32 *)(npc + 0x558) = 90.0f;
        *(f32 *)(npc + 0x564) = 90.0f;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x544));
    if (other != NULL) {
        *(s32 *)(other + 0x51c) = 1;
    }
}

} // extern "C"
