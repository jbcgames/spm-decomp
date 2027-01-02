#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>

extern "C" {
extern const char *lbl_80d7b2d8[];
s32 func_80c5608c(EvtEntry *evt, bool isFirstCall);

s32 func_80c5608c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 *args = (s32 *)evt->pCurData;
    u32 i;
    for (i = 0; i < 60; i++) {
        if (mobjNameToPtrNoAssert(lbl_80d7b2d8[i]) == NULL) {
            break;
        }
    }
    if (i >= 60) {
        evtSetValue(evt, args[0], 0);
    } else {
        evtSetValue(evt, args[0], (s32)lbl_80d7b2d8[i]);
    }
    return 2;
}
}
