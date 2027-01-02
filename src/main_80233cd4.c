#include <common.h>

extern "C" {

extern void func_80233918(u8 *npc);

s32 func_80233cd4(u8 *evt, s32 isFirstCall);

s32 func_80233cd4(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_80233918(*(u8 **)(evt + 0x168));
    return 2;
}

} // extern "C"
