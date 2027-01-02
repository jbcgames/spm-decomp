#include <common.h>

extern "C" {

extern void func_801c9ae4(u8 *npc, s32 a, f32 f);

s32 func_80224560(u8 *evt, s32 isFirstCall);

s32 func_80224560(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_801c9ae4(*(u8 **)(evt + 0x168), 2, 60.0f);
    return 2;
}

} // extern "C"
