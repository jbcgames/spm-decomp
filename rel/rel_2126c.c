#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <wii/gx.h>

extern "C" {
f32 intplGetValue(s32, s32, s32, f32, f32);
s32 func_80c66b68(EvtEntry *evt, bool isFirstCall);

s32 func_80c66b68(EvtEntry *evt, bool isFirstCall) {
    f32 t = intplGetValue(11, (s32)(*(u32 *)((u8 *)gp + 0x14) % 180), 90, 0.0f, 1.0f);
    f32 inv = 1.0f - t;
    GXColor col;
    (void)evt;
    (void)isFirstCall;

    col.r = (u8)(157.0f * t + 71.0f * inv);
    col.g = (u8)(151.0f * t + 69.0f * inv);
    col.b = (u8)(124.0f * t + 55.0f * inv);
    col.a = 0xff;
    mapGrpSetColor("rakugaki_02", &col);
    return 0;
}
}
