#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801d6f30(void);
extern void animPoseSetDispCallback(s32 id, void *cb, u8 *npc);

s32 func_801d7390(u8 *evt, s32 isFirstCall);

s32 func_801d7390(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part;
    (void)isFirstCall;
    *(f32 *)(npc + 0x51c) = 0.0f;
    part = npcGetPartById(npc, 2);
    animPoseSetDispCallback(*(s32 *)(part + 0x54), (void *)func_801d6f30, npc);
    *(u32 *)(part + 0x2c) |= 6U;
    *(f32 *)(part + 0xf4) = *(f32 *)(npc + 0x51c);
    *(f32 *)(part + 0xf8) = *(f32 *)(npc + 0x51c);
    *(u32 *)(npcGetPartById(npc, 3) + 0x2c) |= 0x800000U;
    *(u32 *)(npcGetPartById(npc, 4) + 0x2c) |= 0x800000U;
    *(u32 *)(npcGetPartById(npc, 5) + 0x2c) |= 0x800000U;
    *(u32 *)(npcGetPartById(npc, 6) + 0x2c) |= 0x800000U;
    return 2;
}

} // extern "C"
