#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z);

s32 func_8021ef3c(u8 *evt, s32 isFirstCall);

s32 func_8021ef3c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);
    f32 h = func_801c38b4(npc);
    (void)isFirstCall;
    func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), 2.0f + *(f32 *)(npc + 0x2a8));
    *(u32 *)(part + 0x30) |= 0x80000800U;
    *(u32 *)(part + 0x2c) |= 6U;
    return 2;
}

} // extern "C"
