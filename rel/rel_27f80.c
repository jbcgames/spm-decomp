#include <common.h>
#include <spm/evtmgr.h>

extern "C" {

extern u8 *lbl_80f65660;

s32 func_80c6d87c(EvtEntry *evt, s32 isFirstCall);

s32 func_80c6d87c(EvtEntry *evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    *lbl_80f65660 = 1;
    return 2;
}

}
