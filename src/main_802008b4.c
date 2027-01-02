#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);

s32 func_802008b4(u8 *evt);

s32 func_802008b4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 a0 = args[0];
    s32 a1 = args[1];
    f32 ang = evtGetFloat(evt, args[2]);
    f32 spd = evtGetFloat(evt, args[3]);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        f32 val = evtGetFloat(evt, a0);
        if (ang < 180.0f) {
            val += spd;
        } else {
            val += -spd;
        }
        evtSetFloat(evt, a0, val);
    } else {
        f32 val = evtGetFloat(evt, a1);
        if (ang >= 90.0f && ang < 270.0f) {
            val += spd;
        } else {
            val += -spd;
        }
        evtSetFloat(evt, a1, val);
    }
    return 2;
}

} // extern "C"
