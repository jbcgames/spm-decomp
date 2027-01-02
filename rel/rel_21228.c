#include <common.h>
#include <spm/evtmgr.h>
#include <spm/itemdrv.h>

extern "C" {
s32 func_80c66b24(EvtEntry *evt, bool isFirstCall);

s32 func_80c66b24(EvtEntry *evt, bool isFirstCall) {
    u8 *item = (u8 *)itemNameToPtr("key");
    (void)evt;
    (void)isFirstCall;
    *(f32 *)(item + 0x48) = -240.0f;
    *(f32 *)(item + 0x4c) = 2.3f;
    return 2;
}
}
