#include <common.h>
#include <spm/evtmgr.h>
#include <msl/string.h>

extern "C" {
extern u8 lbl_8042a988[];
extern u8 lbl_80f64ef8[];
s32 func_80c57180(EvtEntry *evt, bool isFirstCall);

s32 func_80c57180(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    memcpy(lbl_80f64ef8, lbl_8042a988, 0x60);
    *(s32 *)(lbl_80f64ef8 + 0x10) = 1;
    return 2;
}
}
