#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <msl/string.h>

extern "C" {
s32 func_80c77f8c(EvtEntry *evt, bool isFirstCall);
const char *func_80c77fe0(const char *name);
const char *func_80c78050(const char *name);

s32 func_80c77f8c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, "me");
    (void)isFirstCall;
    evtSetFloat(evt, args[0], *(f32 *)(npc + 0x3b8));
    return 2;
}

const char *func_80c77fe0(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "T_9C";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_9B";
}

const char *func_80c78050(const char *name) {
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}
}
