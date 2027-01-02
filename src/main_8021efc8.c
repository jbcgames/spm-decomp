#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_8021efc8(u8 *evt, s32 isFirstCall);

s32 func_8021efc8(u8 *evt, s32 isFirstCall)
{
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);
    (void)isFirstCall;
    *(u32 *)(part + 0x30) &= ~0x80000800U;
    *(u32 *)(part + 0x2c) &= ~6U;
    return 2;
}

} // extern "C"
