#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern f32 reviseAngle(f32 a);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_8024afa4(u8 *evt);

s32 func_8024afa4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 limHi = 180.0f;
    f32 limLo = 0.0f;
    f32 ang = evtGetFloat(evt, args[0]);
    f32 half = evtGetFloat(evt, args[1]);
    s32 outVar = args[2];
    f32 base = 90.0f - half;
    if (*(s32 *)(npc + 0x2ec) == 1) {
        limLo = 90.0f;
        limHi = 270.0f;
        base += 90.0f;
    }
    f32 a = reviseAngle(base);
    if (ang < a && ang >= limLo) {
        evtSetFloat(evt, outVar, a);
        return 2;
    }
    a = reviseAngle(2.0f * half + a);
    if (ang > a && ang < limHi) {
        evtSetFloat(evt, outVar, a);
        return 2;
    }
    a = reviseAngle(180.0f + a);
    if (ang > a && ang < limLo) {
        evtSetFloat(evt, outVar, a);
        return 2;
    }
    a = reviseAngle(a - 2.0f * half);
    if (ang < a && ang >= limHi) {
        evtSetFloat(evt, outVar, a);
    }
    return 2;
}

} // extern "C"
