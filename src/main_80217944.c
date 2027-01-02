#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80217944(u8 *evt);

s32 func_80217944(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 x = (f32)evtGetValue(evt, args[0]);
    f32 z = (f32)evtGetValue(evt, args[1]);
    s32 res = 0;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (*(s32 *)(npc + 0x508) == 1) {
            if (*(f32 *)(npc + 0x2a0) > x) {
                res = 1;
            }
        } else {
            if (*(f32 *)(npc + 0x2a0) < x) {
                res = 1;
            }
        }
    } else {
        if (*(s32 *)(npc + 0x508) == 1) {
            if (*(f32 *)(npc + 0x2a8) > z) {
                res = 1;
            }
        } else {
            if (*(f32 *)(npc + 0x2a8) < z) {
                res = 1;
            }
        }
    }
    evtSetValue(evt, args[2], res);
    return 2;
}

} // extern "C"
