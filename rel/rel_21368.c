#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <msl/string.h>

extern "C" {
void func_8025182c(s32, f32, f32, f32, f32);
const char *func_80c66c64(const char *name);
const char *func_80c66cd4(const char *name);
s32 func_80c66dac(EvtEntry *evt, bool isFirstCall);
s32 func_80c66ee4(EvtEntry *evt, bool isFirstCall);
s32 func_80c66f50(EvtEntry *evt, bool isFirstCall);

const char *func_80c66c64(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 1) {
        return name;
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}

const char *func_80c66cd4(const char *name) {
    s8 ch = *((s8 *)marioGetPtr() + 0x38);
    if (ch == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_5";
        }
        if (strcmp(name, "T_1") == 0) {
            return "T_1D";
        }
    }
    if (ch == 2) {
        if (strcmp(name, "S_1") == 0) {
            return "S_5";
        }
        if (strcmp(name, "T_1") == 0) {
            return "T_1K";
        }
    }
    return name;
}

s32 func_80c66dac(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 mode = evtGetValue(evt, args[0]);
    f32 t = evtGetFloat(evt, args[1]);
    f32 x, y;
    (void)isFirstCall;

    switch (mode) {
        case 0:
            x = -15.0f * t + 68.5f;
            y = (-44.5f * t) * t + 44.5f;
            break;
        case 1:
            x = -30.0f * t + 53.5f;
            y = 22.0f * (4.0f * t + (-4.0f * t) * t);
            break;
        case 2:
            x = -23.5f * t + 23.5f;
            y = 11.0f * (4.0f * t + (-4.0f * t) * t);
            break;
    }
    evtSetFloat(evt, args[2], x);
    evtSetFloat(evt, args[3], y);
    return 2;
}

s32 func_80c66ee4(EvtEntry *evt, bool isFirstCall) {
    u8 *npc = (u8 *)npcNameToPtr("\x83\x68\x83\x68\x83\x93\x83\x5E\x83\x58");
    (void)evt;
    (void)isFirstCall;
    func_8025182c(0, *(f32 *)(npc + 0x2a0) - 15.0f, *(f32 *)(npc + 0x2a4) + 30.0f, *(f32 *)(npc + 0x2a8) + 5.0f, 1.0f);
    return 2;
}

s32 func_80c66f50(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    (void)isFirstCall;
    evtSetValue(evt, evt->pCurData[0], (s32)((*(u32 *)(mp + 0x8) >> 23) & 1));
    return 2;
}
}
