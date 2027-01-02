#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_801c8d54(u8 *npc);

s32 func_801e38a8(u8 *evt, s32 isFirstCall);

s32 func_801e38a8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    marioGetPtr();
    if (!(*(u32 *)(npc + 0xc) & 0x400U)) {
        func_801c8d54(npc);
        *(u32 *)(npc + 8) |= 8U;
        *(f32 *)(npc + 0x3bc) = 200.0f;
        *(f32 *)(npc + 0x3b8) = 130.0f;
    }
    return 2;
}

} // extern "C"
