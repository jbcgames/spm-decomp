#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
s32 func_80c77834(EvtEntry *evt, bool isFirstCall);
const char *func_80c77874(const char *name);

s32 func_80c77834(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    return 2;
}

const char *func_80c77874(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}
}
