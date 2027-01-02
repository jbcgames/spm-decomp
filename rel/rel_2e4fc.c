#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <msl/string.h>

extern "C" {
extern s32 lbl_80f65670[];
u8 *func_80130e80(s32);

s32 func_80c73df8(EvtEntry *evt, bool isFirstCall);
s32 func_80c73e40(EvtEntry *evt, bool isFirstCall);
s32 func_80c73f68(EvtEntry *evt, bool isFirstCall);

s32 func_80c73df8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    if (evtGetValue(evt, evt->pCurData[0]) != 0) {
        marioEffectFlagOn(1);
    } else {
        marioEffectFlagOff(1);
    }
    return 2;
}

s32 func_80c73e40(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 count = 0;
    (void)isFirstCall;

    if (pouchCheckHaveItem(0x5b)) {
        lbl_80f65670[count++] = 0x5b;
    }
    if (pouchCheckHaveItem(0x5c)) {
        lbl_80f65670[count++] = 0x5c;
    }
    if (pouchCheckHaveItem(0x5d)) {
        lbl_80f65670[count++] = 0x5d;
    }
    if (pouchCheckHaveItem(0x5e)) {
        lbl_80f65670[count++] = 0x5e;
    }
    if (pouchCheckHaveItem(0x5f)) {
        lbl_80f65670[count++] = 0x5f;
    }
    lbl_80f65670[count] = -1;
    evtSetValue(evt, args[0], count);
    return 2;
}

s32 func_80c73f68(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    f32 dx = evtGetFloat(evt, args[2]);
    f32 dy = evtGetFloat(evt, args[3]);
    f32 dz = evtGetFloat(evt, args[4]);
    u8 *p;
    (void)isFirstCall;
    (void)dy;

    p = func_80130e80(0);
    if (!p) {
        return 2;
    }
    if (!*(HitObj **)(p + 0x30)) {
        return 2;
    }
    if (strcmp(name1, hitGetName(*(HitObj **)(p + 0x30))) != 0 &&
        strcmp(name2, hitGetName(*(HitObj **)(p + 0x30))) != 0) {
        return 2;
    }
    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return 2;
}
}
