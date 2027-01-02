#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/mario_pouch.h>
#include <spm/swdrv.h>
#include <msl/string.h>

extern "C" {
extern u8 lbl_80e025e8[];
extern s32 lbl_80f656b0[];
void *func_800a1260(s32, s32, f32, f32, f32, f32, s32, s32);
void func_800a13f0(void *, s32, s32);
void __assert2(const char *, s32, const char *, const char *, ...);

s32 func_80c746c0(EvtEntry *evt, bool isFirstCall);
s32 func_80c74764(EvtEntry *evt, bool isFirstCall);
s32 func_80c74824(EvtEntry *evt, bool isFirstCall);
const char *func_80c748e0(void *unused, const char *name);
s32 func_80c74954(EvtEntry *evt, bool isFirstCall);

s32 func_80c746c0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 param = evtGetValue(evt, args[1]);
    void *eff;
    (void)isFirstCall;

    eff = func_800a1260(2, 1, 0.0f, 0.0f, 0.0f, 1.0f, 0, 0);
    func_800a13f0(eff, -1, param);
    effSetName((EffEntry *)eff, name);
    return 2;
}

s32 func_80c74764(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    u32 i;
    (void)isFirstCall;

    for (i = 0; i < 10; i++) {
        if (strcmp(name, *(const char **)(lbl_80e025e8 + i * 0x3c + 0x8)) == 0) {
            evtSetValue(evt, args[1], swGet(*(s32 *)(lbl_80e025e8 + i * 0x3c + 0x10) + 130000000));
            return 2;
        }
    }
    __assert2("an4_03.c", 0xfd, "0", "\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
    return 2;
}

s32 func_80c74824(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    u32 i;
    (void)isFirstCall;

    for (i = 0; i < 10; i++) {
        if (strcmp(name, *(const char **)(lbl_80e025e8 + i * 0x3c + 0x8)) == 0) {
            swSet(*(s32 *)(lbl_80e025e8 + i * 0x3c + 0x10) + 130000000);
            return 2;
        }
    }
    __assert2("an4_03.c", 0x10e, "0", "\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
    return 2;
}

const char *func_80c748e0(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_2b";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_2";
}

s32 func_80c74954(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 count = 0;
    (void)isFirstCall;

    if (pouchCheckHaveItem(0x29)) {
        lbl_80f656b0[count++] = 0x29;
    }
    if (pouchCheckHaveItem(0x2a)) {
        lbl_80f656b0[count++] = 0x2a;
    }
    if (pouchCheckHaveItem(0x2b)) {
        lbl_80f656b0[count++] = 0x2b;
    }
    lbl_80f656b0[count] = -1;
    evtSetValue(evt, args[0], count);
    return 2;
}
}
