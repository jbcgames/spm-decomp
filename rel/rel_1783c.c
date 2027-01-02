#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <msl/string.h>

extern "C" {
extern const char *lbl_80dad1d8[];
const char *func_80c5d138(const char *name);
s32 func_80c5d1a0(EvtEntry *evt, bool isFirstCall);

const char *func_80c5d138(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(name, "S_1") == 0) {
        return "S_1B";
    }
    return name;
}

s32 func_80c5d1a0(EvtEntry *evt, bool isFirstCall) {
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    (void)isFirstCall;
    mapObjFlagOff(0, lbl_80dad1d8[idx], 1);
    idx--;
    if (idx < 0) {
        idx = 4;
    }
    mapObjFlagOn(0, lbl_80dad1d8[idx], 1);
    return 2;
}
}
