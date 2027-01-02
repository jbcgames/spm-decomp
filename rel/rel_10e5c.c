#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>

extern "C" {
s32 func_80c56758(EvtEntry *evt, bool isFirstCall);

s32 func_80c56758(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *mp = (u8 *)marioGetPtr();
    u8 *m0 = (u8 *)mobjNameToPtrNoAssert("b_00");
    u8 *m1 = (u8 *)mobjNameToPtrNoAssert("b_01");

    if (m0 != NULL && m1 != NULL && *(s32 *)(mp + 0x3a8) == 3) {
        if (camCheck3d(5)) {
            if (fabsf(*(f32 *)(m0 + 0x18) - *(f32 *)(m1 + 0x18)) < 25.0f &&
                fabsf(*(f32 *)(m0 + 0x1c) - *(f32 *)(m1 + 0x1c)) < 25.0f &&
                fabsf(*(f32 *)(m0 + 0x20) - *(f32 *)(m1 + 0x20)) < 25.0f) {
                *(u32 *)(m1 + 0) |= 8;
            }
        } else {
            if (fabsf(*(f32 *)(m0 + 0x18) - *(f32 *)(m1 + 0x18)) < 25.0f &&
                fabsf(*(f32 *)(m0 + 0x1c) - *(f32 *)(m1 + 0x1c)) < 25.0f) {
                *(u32 *)(m1 + 0) |= 8;
            }
        }
    }
    return 0;
}
}
