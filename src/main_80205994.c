#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

s32 func_80205994(u8 *evt, s32 isFirstCall);

s32 func_80205994(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(u32 *)(marioGetPtr() + 4) & 0x00400000U) {
        *(u32 *)(npc + 8) &= ~8U;
    }
    return 2;
}

} // extern "C"
