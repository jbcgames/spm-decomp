#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <msl/string.h>

extern "C" {
void *func_800a1260(s32, s32, f32, f32, f32, f32, s32, s32);
void func_800a13f0(void *, s32, s32);

const char *func_80c745a4(void *unused, const char *name);
s32 func_80c7461c(EvtEntry *evt, bool isFirstCall);

const char *func_80c745a4(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_4";
}

s32 func_80c7461c(EvtEntry *evt, bool isFirstCall) {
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
}
