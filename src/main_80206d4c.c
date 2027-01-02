#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);
extern void func_801cd3bc(u8 *npc, s32 a, s32 b);

void func_80206d4c(u8 *npc, s32 a, s32 b);

void func_80206d4c(u8 *npc, s32 a, s32 b)
{
    *(s32 *)(npc + 0x2f8) = 0xc;
    *(s32 *)(npc + 0x514) = (s32)reviseAngle(180.0f + (f32)*(s32 *)(npc + 0x514));
    func_801cd3bc(npc, a, b);
}

} // extern "C"
