#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern s32 rand(void);
extern f32 reviseAngle(f32 angle);

s32 func_801f8a70(u8 *evt);

s32 func_801f8a70(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 out = args[0];
    f32 lo = evtGetFloat(evt, args[1]);
    f32 hi = evtGetFloat(evt, args[2]);
    f32 cur = evtGetFloat(evt, out);
    f32 diff = hi - lo;
    f32 ang;
    if (diff <= 0.0f) {
        ang = cur + lo;
    } else {
        ang = cur + (lo + (f32)(rand() % (s32)diff));
    }
    ang = reviseAngle(ang);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang >= 180.0f && ang < 360.0f) {
            ang = 270.0f;
        } else {
            ang = 90.0f;
        }
    }
    evtSetFloat(evt, out, ang);
    return 2;
}

} // extern "C"
