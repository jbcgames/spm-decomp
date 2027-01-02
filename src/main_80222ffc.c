#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80222ffc(u8 *evt, s32 isFirstCall);

s32 func_80222ffc(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    f32 x, z;
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (*(f32 *)(m + 0x5c) > *(f32 *)(npc + 0x2a0)) {
            x = *(f32 *)(npc + 0x2a0) - 200.0f;
        } else {
            x = 200.0f + *(f32 *)(npc + 0x2a0);
        }
        z = *(f32 *)(npc + 0x2a8);
    } else {
        if (*(f32 *)(m + 0x64) > *(f32 *)(npc + 0x2a8)) {
            z = *(f32 *)(npc + 0x2a8) - 100.0f;
        } else {
            z = 100.0f + *(f32 *)(npc + 0x2a8);
        }
        x = *(f32 *)(npc + 0x2a0);
    }
    evtSetValue(evt, args[0], (s32)x);
    evtSetValue(evt, args[1], (s32)z);
    return 2;
}

} // extern "C"
