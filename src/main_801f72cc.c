#include <common.h>

extern "C" {

extern void func_801c8d54(u8 *npc);

s32 func_801f72cc(u8 *evt, s32 isFirstCall);

s32 func_801f72cc(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_801c8d54(*(u8 **)(evt + 0x168));
    return 2;
}

} // extern "C"
