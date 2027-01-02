#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 a);

void func_801d9d24(u8 *npc);

void func_801d9d24(u8 *npc)
{
    *(f32 *)(npc + 0x514) = reviseAngle(*(f32 *)(npc + 0x514) + 180.0f);
    *(s32 *)(npc + 0x2f8) = 0xc;
}

} // extern "C"
