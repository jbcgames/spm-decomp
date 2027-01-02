#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
void *func_8024f6ec(s32, f32, f32, f32, f32);
void func_8024f7e4(void *, s32, const char *);
void effSetName(void *, const char *);
const char *func_80c5c150(const char *name);
const char *func_80c5c21c(const char *name);
const char *func_80c5c290(const char *name);
const char *func_80c5c304(const char *name);
s32 func_80c5c36c(EvtEntry *evt, bool isFirstCall);

const char *func_80c5c150(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "T_1") == 0) {
            return "T_1D";
        }
        if (strcmp(name, "S_1") == 0) {
            return "S_5";
        }
    } else {
        if (strcmp(name, "T_1") == 0) {
            return "T_1K";
        }
        if (strcmp(name, "S_1") == 0) {
            return "S_5";
        }
    }
    return name;
}

const char *func_80c5c21c(const char *name) {
    if (strcmp(name, "T_1") == 0) {
        return "T_9B";
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "T_9";
}

const char *func_80c5c290(const char *name) {
    if (strcmp(name, "T_1") == 0) {
        return "T_1F";
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1E";
}

const char *func_80c5c304(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(name, "S_1") == 0) {
        return "S_1B";
    }
    return name;
}

s32 func_80c5c36c(EvtEntry *evt, bool isFirstCall) {
    void *eff;
    (void)evt;
    (void)isFirstCall;
    eff = func_8024f6ec(0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_8024f7e4(eff, -1, "\x83\x8b\x83\x43\x81\x5b\x83\x57");
    effSetName(eff, "eff");
    return 2;
}
}
