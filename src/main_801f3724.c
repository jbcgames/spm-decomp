#include <common.h>

extern "C" {

extern void func_801950f8(u8 *npc, f32 f);

s32 func_801f3724(u8 *evt, s32 isFirstCall);

s32 func_801f3724(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(s32 *)(npc + 0x538) = 0;
    func_801950f8(npc, 1.0f);
    return 2;
}

} // extern "C"
