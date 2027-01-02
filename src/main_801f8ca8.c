#include <common.h>

extern "C" {

extern void func_801f8bc0(u8 *npc);

s32 func_801f8ca8(u8 *evt, s32 isFirstCall);

s32 func_801f8ca8(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_801f8bc0(*(u8 **)(evt + 0x168));
    return 2;
}

} // extern "C"
