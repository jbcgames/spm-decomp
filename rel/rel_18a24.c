#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
void __assert(const char *, s32, const char *);
s32 func_80c5e320(EvtEntry *evt, bool isFirstCall);
s32 func_80c5e3ac(EvtEntry *evt, bool isFirstCall);
s32 func_80c5e45c(EvtEntry *evt, bool isFirstCall);

s32 func_80c5e320(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 count = 0;
    (void)isFirstCall;

    if (evtGetValue(NULL, -129998980) != 0) {
        count = 1;
    }
    if (evtGetValue(NULL, -129998978) != 0) {
        count++;
    }
    evtSetValue(evt, args[0], count);
    return 2;
}

s32 func_80c5e3ac(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = NULL;
    (void)isFirstCall;

    switch (evtGetValue(NULL, -170000000 + 354)) {
        case 1:
            name = "buka1";
            break;
        case 2:
            name = "buka2";
            break;
        default:
            __assert("gn3_01.c", 0x1b9, "0");
            break;
    }
    evtSetValue(evt, args[0], (s32)name);
    return 2;
}

s32 func_80c5e45c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = NULL;
    (void)isFirstCall;

    switch (evtGetValue(NULL, -170000000 + 354)) {
        case 1:
            name = "buka2";
            break;
        case 2:
            name = "buka1";
            break;
        default:
            __assert("gn3_01.c", 0x1d0, "0");
            break;
    }
    evtSetValue(evt, args[0], (s32)name);
    return 2;
}
}
