#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

s32 func_80234f44(u8 *evt, s32 isFirstCall);

s32 func_80234f44(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (*(f32 *)(npc + 0x2a0) <= *(f32 *)(m + 0x5c)) {
            *(s32 *)(npc + 0x508) = 1;
        } else {
            *(s32 *)(npc + 0x508) = -1;
        }
    } else {
        if (*(f32 *)(npc + 0x2a8) <= *(f32 *)(m + 0x64)) {
            *(s32 *)(npc + 0x508) = 1;
        } else {
            *(s32 *)(npc + 0x508) = -1;
        }
    }
    return 2;
}

} // extern "C"
