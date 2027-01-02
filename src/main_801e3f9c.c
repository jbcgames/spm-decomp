#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801c65e8(s32 a, u8 *part, s32 b, s32 c, s32 d, s32 e);

s32 func_801e3f9c(u8 *evt, s32 isFirstCall);

s32 func_801e3f9c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *sub = *(u8 **)(npc + 0x720);
    u8 *part;
    (void)isFirstCall;
    *(void **)(npc + 0x720) = NULL;
    *(s32 *)(sub + 0x2f8) = 1;
    *(s32 *)(sub + 0x14) = 0x14;
    *(s32 *)(sub + 0x4f4) = 0x63;
    *(s32 *)(sub + 0x4fc) = 0;
    *(f32 *)(sub + 0x3bc) = 60.0f;
    *(f32 *)(sub + 0x3b8) = 100.0f;
    *(f32 *)(sub + 0x3b4) = *(f32 *)(sub + 0x3c0) = *(f32 *)(npc + 0x3b4);
    *(u64 *)(sub + 0x438) = *(u64 *)(gp + 0xf8);
    *(s32 *)(sub + 0x41c) = 0;
    *(s32 *)(sub + 0x418) = 0;
    *(u8 **)(sub + 0x20) = npc;
    *(s32 *)(sub + 0x340) = *(s32 *)(npc + 0);
    *(s32 *)(sub + 0x300) = 4;
    part = npcGetPartById(sub, *(s32 *)(sub + 0x4f8));
    func_801c65e8(0, part, *(s32 *)(sub + 0x14), *(s32 *)(sub + 0x4f4), *(s32 *)(sub + 0x4fc), 0);
    return 2;
}

} // extern "C"
