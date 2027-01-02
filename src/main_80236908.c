#include <common.h>

extern "C" {

void func_80236908(u8 *part);

void func_80236908(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *other = *(u8 **)(part + 0x38c);
    f32 dx = (f32)(-(*(s32 *)(npc + 0x508))) * (*(f32 *)(other + 0x3c) + *(f32 *)(part + 0x3c));
    f32 x = *(f32 *)(other + 8);
    *(f32 *)(part + 8) = x;
    *(f32 *)(part + 0xc) = *(f32 *)(other + 0xc);
    *(f32 *)(part + 0x10) = *(f32 *)(other + 0x10);
    *(f32 *)(part + 8) = x + dx * 0.5f;
}

} // extern "C"
