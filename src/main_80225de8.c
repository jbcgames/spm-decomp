#include <common.h>

extern "C" {

extern void func_80225d34(u8 *npc, s32 idx);

s32 func_80225de8(u8 *evt, s32 isFirstCall);

s32 func_80225de8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    func_80225d34(npc, 0);
    func_80225d34(npc, 1);
    func_80225d34(npc, 2);
    return 2;
}

} // extern "C"
