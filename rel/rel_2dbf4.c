#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
const char *func_80c734f0(const char *name);
const char *func_80c73564(const char *name);
s32 func_80c735d8(EvtEntry *evt, bool isFirstCall);

const char *func_80c734f0(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "S_1E";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_1F";
}

const char *func_80c73564(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "S_1C";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_1C";
}

s32 func_80c735d8(EvtEntry *evt, bool isFirstCall) {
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
}
