#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>

extern "C" {

extern const char *lbl_80def2a8[];
extern const char *lbl_80def2b8[];

s32 func_80c6f1dc(EvtEntry *evt, s32 isFirstCall);
s32 func_80c6f244(EvtEntry *evt, s32 isFirstCall);

s32 func_80c6f1dc(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    const char *msg;
    (void)isFirstCall;
    msg = msgSearch(lbl_80def2a8[*(s8 *)((u8 *)marioGetPtr() + 0x38)]);
    evtSetValue(evt, args[0], (s32)msg);
    return 2;
}

s32 func_80c6f244(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx;
    const char *msg;
    (void)isFirstCall;
    idx = evtGetValue(evt, args[0]);
    msg = msgSearch(lbl_80def2b8[idx]);
    evtSetValue(evt, args[1], (s32)msg);
    return 2;
}

}
