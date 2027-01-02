#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

s32 func_802067e0(u8 *evt, s32 isFirstCall);

s32 func_802067e0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        s32 dir = (*(f32 *)(npc + 0x2a0) < *(f32 *)(m + 0x5c)) ? 1 : -1;
        *(s32 *)(npc + 0x508) = dir;
        *(f32 *)(npc + 0x3b4) = (dir > 0) ? 90.0f : 270.0f;
    } else {
        s32 dir = (*(f32 *)(npc + 0x2a8) < *(f32 *)(m + 0x64)) ? 1 : -1;
        *(s32 *)(npc + 0x508) = dir;
        *(f32 *)(npc + 0x3b4) = (dir > 0) ? 180.0f : 0.0f;
    }
    return 2;
}

} // extern "C"
