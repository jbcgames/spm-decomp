#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {
const char *func_80c55340(const char *name);
const char *func_80c553a8(const char *name);
const char *func_80c55418(const char *name);
s32 func_80c554a8(EvtEntry *evt, bool isFirstCall);

const char *func_80c55340(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(name, "S_1") == 0) {
        return "S_1B";
    }
    return name;
}

const char *func_80c553a8(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 1) {
        return name;
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}

const char *func_80c55418(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 1) {
        return name;
    }
    if (strcmp(name, "S_1") == 0) {
        return "T_9C";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_9B";
}

s32 func_80c554a8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    if (*(u32 *)marioGetPtr() & 0x02000000) {
        hitGrpFlagOff(0, "group113", 1);
    } else {
        hitGrpFlagOn(0, "group113", 1);
    }
    return 0;
}
}
