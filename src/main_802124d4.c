#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802124d4(u8 *evt, s32 isFirstCall);

s32 func_802124d4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    f32 np, mp;
    s32 res;
    f32 dy;
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        np = *(f32 *)(npc + 0x2a0);
        mp = *(f32 *)(m + 0x5c);
    } else {
        np = *(f32 *)(npc + 0x2a8);
        mp = *(f32 *)(m + 0x64);
    }
    res = 1;
    if (*(s32 *)(npc + 0x508) == 1) {
        if (np > mp) {
            res = 0;
        }
    } else {
        if (np < mp) {
            res = 0;
        }
    }
    dy = *(f32 *)(m + 0x60) - *(f32 *)(npc + 0x2a4);
    if (-30.0f > dy || 95.0f < dy) {
        res = 0;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
