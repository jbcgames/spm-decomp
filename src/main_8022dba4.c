#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_8022dba4(u8 *part);

void func_8022dba4(u8 *part)
{
    u8 *other = npcGetPartById(*(u8 **)(part + 0x388), 2);
    u8 *npc = *(u8 **)(part + 0x388);
    *(f32 *)(part + 8) = *(f32 *)(other + 8);
    *(f32 *)(part + 0xc) = *(f32 *)(other + 0xc);
    *(f32 *)(part + 0x10) = *(f32 *)(other + 0x10);
    *(f32 *)(part + 0xc) += *(f32 *)(part + 0x24);
    *(f32 *)(part + 0x10) += *(f32 *)(part + 0x28);
    *(f32 *)(part + 8) += *(f32 *)(part + 0x20) * (f32)*(s32 *)(npc + 0x508);
}

} // extern "C"
