#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 func_801c38b4(u8 *npc);

s32 func_80232aac(u8 *evt, s32 isFirstCall);

s32 func_80232aac(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);
    (void)isFirstCall;
    *(f32 *)(part + 0x24) = -(*(f32 *)(part + 0x40)) * *(f32 *)(npc + 0xe8);
    *(f32 *)(npc + 0x94) = 0.0f;
    *(f32 *)(npc + 0x4bc) = 0.5f * (-func_801c38b4(npc));
    *(f32 *)(npc + 0x4a8) = func_801c38b4(npc);
    *(f32 *)(npc + 0x3ac) = -func_801c38b4(npc) + 10.0f * *(f32 *)(npc + 0xe8);
    return 2;
}

} // extern "C"
