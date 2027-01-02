#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {
extern const char *lbl_80e07058[];
extern char lbl_80f656c0[];

s32 func_80c74d5c(EvtEntry *evt, bool isFirstCall);
s32 func_80c74dbc(EvtEntry *evt, bool isFirstCall);
s32 func_80c74e74(EvtEntry *evt, bool isFirstCall);
const char *func_80c74f24(void *unused, const char *name);

s32 func_80c74d5c(EvtEntry *evt, bool isFirstCall) {
    u8 *p = ((u8 *(*)(void))func_8002d890)();
    s32 n = ((s32 (*)(void))func_8002d89c)();
    s32 i;
    (void)evt;
    (void)isFirstCall;

    for (i = 0; i < n; i++, p += 0x2a8) {
        if (*(u32 *)p & 1) {
            *(u32 *)(p + 4) |= 0x4000;
        }
    }
    return 2;
}

s32 func_80c74dbc(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *mp = (u8 *)marioGetPtr();
    (void)isFirstCall;

    if (*(u16 *)(mp + 0x2c) == 0x19) {
        evtSetFloat(evt, args[0], *(f32 *)(mp + 0x3d8));
        evtSetFloat(evt, args[1], *(f32 *)(mp + 0x3dc));
        evtSetFloat(evt, args[2], *(f32 *)(mp + 0x3e0));
    } else {
        evtSetFloat(evt, args[0], *(f32 *)(mp + 0x5c));
        evtSetFloat(evt, args[1], *(f32 *)(mp + 0x60));
        evtSetFloat(evt, args[2], *(f32 *)(mp + 0x64));
    }
    return 2;
}

s32 func_80c74e74(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *mp = (u8 *)marioGetPtr();
    const char *charName = msgSearch(lbl_80e07058[*((s8 *)mp + 0x38)]);
    const char *fmt = msgSearch("stg7_4_109");
    (void)isFirstCall;

    sprintf(lbl_80f656c0, fmt, charName);
    evtSetValue(evt, args[0], (s32)lbl_80f656c0);
    evtSetValue(evt, args[1], (s32)msgSearch(lbl_80e07058[*((s8 *)mp + 0x38)]));
    return 2;
}

const char *func_80c74f24(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_8";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_8";
}
}
