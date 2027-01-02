#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
void *func_800a1260(s32, s32, f32, f32, f32, f32, s32, s32);
void func_800a13f0(void *, s32, s32);
u8 *func_80130e80(s32);

s32 func_80c74a2c(EvtEntry *evt, bool isFirstCall);
const char *func_80c74ad0(void *unused, const char *name);
const char *func_80c74b48(const char *name);
const char *func_80c74bb0(void *unused, const char *name);
s32 func_80c74c28(EvtEntry *evt, bool isFirstCall);

s32 func_80c74a2c(EvtEntry *evt, bool isFirstCall) {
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

const char *func_80c74ad0(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_6";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_6";
}

const char *func_80c74b48(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(name, "S_1") == 0) {
        return "S_1B";
    }
    return name;
}

const char *func_80c74bb0(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_4";
}

s32 func_80c74c28(EvtEntry *evt, bool isFirstCall) {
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
