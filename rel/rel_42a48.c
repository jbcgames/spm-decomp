#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern s32 lbl_80f65ba4;

s32 func_80c88344(EvtEntry *evt, s32 isFirstCall);

s32 func_80c88344(EvtEntry *evt, s32 isFirstCall) {
    (void)isFirstCall;
    evtSetValue(evt, evt->pCurData[0], lbl_80f65ba4);
    return 2;
}

}
