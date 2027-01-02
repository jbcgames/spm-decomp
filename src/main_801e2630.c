#include <common.h>

extern "C" {

void func_801e2630(u8 *part);

void func_801e2630(u8 *part)
{
    s32 dir = *(s32 *)(part + 0x48);
    u8 *npc;
    if (*(u32 *)(part + 0x2c) & 0x200000U) {
        dir = *(s32 *)(*(u8 **)(part + 0x388) + 0x508);
    }
    npc = *(u8 **)(part + 0x388);
    *(f32 *)(part + 8) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(part + 0xc) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(part + 0x10) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(part + 8) += *(f32 *)(part + 0x20) * (f32)dir;
    *(f32 *)(part + 0xc) += *(f32 *)(part + 0x24);
    *(f32 *)(part + 0x10) += *(f32 *)(part + 0x28);
}

} // extern "C"
