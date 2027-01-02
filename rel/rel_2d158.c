#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/msgdrv.h>

extern "C" {
extern u8 *lbl_80f65660;
extern u8 itemDataTable[];
s32 func_80028774(void);

s32 func_80c72a54(EvtEntry *evt, bool isFirstCall);
s32 func_80c72b38(EvtEntry *evt, bool isFirstCall);
s32 func_80c72c00(EvtEntry *evt, bool isFirstCall);
s32 func_80c72c40(EvtEntry *evt, bool isFirstCall);
s32 func_80c72c78(EvtEntry *evt, bool isFirstCall);

s32 func_80c72a54(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;

    if (*(u32 *)(lbl_80f65660 + 0x54) & 0x8000) {
        evtSetValue(evt, args[1], 0);
        return 2;
    }
    if (!(*(u32 *)(lbl_80f65660 + 0x54) & (1 << idx))) {
        evtSetValue(evt, args[1], 0);
        return 2;
    }
    *(s32 *)(lbl_80f65660 + 0x58 + idx * 4) -= 1;
    if (*(s32 *)(lbl_80f65660 + 0x58 + idx * 4) > 0) {
        evtSetValue(evt, args[1], 1);
        return 2;
    }
    evtSetValue(evt, args[1], 2);
    return 2;
}

s32 func_80c72b38(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 item = evtGetValue(evt, args[0]);
    s32 level = evtGetValue(evt, args[1]);
    (void)isFirstCall;

    if (item == 0xae) {
        evtSetValue(evt, args[2], *(u16 *)(itemDataTable + item * 0x2c + 0x1c));
        evtSetValue(evt, args[3], *(s16 *)(itemDataTable + item * 0x2c + 0x1e) + level * 100);
    } else {
        evtSetValue(evt, args[2], *(u16 *)(itemDataTable + item * 0x2c + 0x1c));
        evtSetValue(evt, args[3], *(s16 *)(itemDataTable + item * 0x2c + 0x1e));
    }
    return 2;
}

s32 func_80c72c00(EvtEntry *evt, bool isFirstCall) {
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    (void)isFirstCall;
    *(s32 *)(lbl_80f65660 + 0x94) += val;
    return 2;
}

s32 func_80c72c40(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    evtSetValue(evt, evt->pCurData[0], *(s32 *)(lbl_80f65660 + 0x94));
    return 2;
}

s32 func_80c72c78(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 item = func_80028774();
    const char *msg = msgSearch(*(const char **)(itemDataTable + item * 0x2c + 0x10));
    (void)isFirstCall;
    evtSetValue(evt, args[0], (s32)msg);
    evtSetValue(evt, args[1], item);
    return 2;
}
}
