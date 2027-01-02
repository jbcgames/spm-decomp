#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/mario.h>

extern "C" {
extern const char *lbl_80e284d0[];

s32 func_80c785dc(EvtEntry *evt, bool isFirstCall);
s32 func_80c78640(EvtEntry *evt, bool isFirstCall);
s32 func_80c78728(EvtEntry *evt, bool isFirstCall);

s32 func_80c785dc(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 v = 0;
    (void)isFirstCall;
    if (fadeIsFinish()) {
        v = 1;
    }
    evtSetValue(evt, args[0], v);
    return 2;
}

s32 func_80c78640(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    (void)isFirstCall;
    if (evtGetValue(evt, evt->pCurData[0]) != 0) {
        lbl_80e284d0[0xd] = "ls3_03";
        lbl_80e284d0[0xe] = "doa1_l";
        return 2;
    }
    if (*(f32 *)(mp + 0x5c) > 500.0f && *(f32 *)(mp + 0xf0) > *(f32 *)(mp + 0x60) && *(f32 *)(mp + 0xd8) > 200.0f) {
        lbl_80e284d0[0xd] = "ls3_03";
        lbl_80e284d0[0xe] = "doa1_l";
        evtSetValue(NULL, (s32)0xf84060a4, 1);
        return 2;
    }
    return 0;
}

s32 func_80c78728(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    lbl_80e284d0[0xd] = "ls3_02";
    lbl_80e284d0[0xe] = "doa1_l";
    return 2;
}
}
