#include <common.h>

extern "C" {

extern void func_801ca2d8(u8 *npc);

s32 func_802172d4(u8 *evt, s32 isFirstCall);

s32 func_802172d4(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_801ca2d8(*(u8 **)(evt + 0x168));
    return 2;
}

} // extern "C"
