#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_8022e7e0(u8 *npc, u8 *part);

s32 func_802301d0(u8 *evt, s32 isFirstCall);

s32 func_802301d0(u8 *evt, s32 isFirstCall)
{
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);
    (void)isFirstCall;
    func_8022e7e0(*(u8 **)(evt + 0x168), part);
    return 2;
}

} // extern "C"
