#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
extern const char *lbl_80e2a608[];

s32 func_80c78cdc(EvtEntry *evt, bool isFirstCall);
s32 func_80c78d2c(EvtEntry *evt, bool isFirstCall);

s32 func_80c78cdc(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    lbl_80e2a608[0xd] = "ls3_11";
    lbl_80e2a608[0xe] = "doa1_l";
    evtSetValue(NULL, (s32)0xf84060a5, 1);
    return 2;
}

s32 func_80c78d2c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    lbl_80e2a608[0xd] = "ls3_10";
    lbl_80e2a608[0xe] = "doa1_l";
    return 2;
}
}
