#include <common.h>

extern "C" {

extern u8 lbl_804932c8[];
extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_80207040(u8 *npc);

void func_80207040(u8 *npc)
{
    u8 *part;
    *(f32 *)(npc + 0xb4) = 0.0f;
    *(f32 *)(npc + 0xbc) = 0.0f;
    *(f32 *)(npc + 0x90) = 0.0f;
    *(f32 *)(npc + 0xe4) = 1.0f;
    *(f32 *)(npc + 0xe8) = 1.0f;
    *(u32 *)(npc + 8) |= 8U;
    part = npcGetPartById(npc, 1);
    *(f32 *)(part + 0x3c) = *(f32 *)(lbl_804932c8 + 0x1c);
    *(f32 *)(part + 0x40) = *(f32 *)(lbl_804932c8 + 0x20);
    *(f32 *)(part + 0x24) = *(f32 *)(lbl_804932c8 + 0x40);
}

} // extern "C"
