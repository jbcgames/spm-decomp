#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>

extern "C" {
s32 func_80146f0c(void);
s32 func_80c56ffc(EvtEntry *evt, bool isFirstCall);
s32 func_80c5705c(EvtEntry *evt, bool isFirstCall);

s32 func_80c56ffc(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    if (func_80146f0c() == 0) {
        return 0;
    }
    return evtGetValue(evt, -90000000) == 0 ? 2 : 0;
}

s32 func_80c5705c(EvtEntry *evt, bool isFirstCall) {
    u8 *mp;
    u8 *mobj;
    u8 *np;
    (void)evt;
    (void)isFirstCall;
    mp = (u8 *)marioGetPtr();
    mobj = (u8 *)mobjNameToPtrNoAssert("sw");
    np = *(u8 **)(mp + 0x3a4);
    if (mobj != NULL && np != NULL && *(s32 *)(mp + 0x3a8) == 1) {
        if (camCheck3d(5)) {
            if (fabsf(*(f32 *)(mobj + 0x18) - *(f32 *)(np + 0x2a0)) < 25.0f &&
                fabsf(*(f32 *)(mobj + 0x1c) - *(f32 *)(np + 0x2a4)) < 25.0f &&
                fabsf(*(f32 *)(mobj + 0x20) - *(f32 *)(np + 0x2a8)) < 25.0f) {
                *(u32 *)mobj |= 8;
            }
        } else {
            if (fabsf(*(f32 *)(mobj + 0x18) - *(f32 *)(np + 0x2a0)) < 25.0f &&
                fabsf(*(f32 *)(mobj + 0x1c) - *(f32 *)(np + 0x2a4)) < 25.0f) {
                *(u32 *)mobj |= 8;
            }
        }
    }
    return 0;
}
}
