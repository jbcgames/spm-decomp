#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

s32 func_801e536c(u8 *evt, s32 isFirstCall);

s32 func_801e536c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    (void)isFirstCall;
    if (*(f32 *)(npc + 0x2a0) < *(f32 *)(m + 0x5c)) {
        *(s32 *)(npc + 0x52c) = 4;
    } else {
        *(s32 *)(npc + 0x52c) = 3;
    }
    return 2;
}

} // extern "C"
