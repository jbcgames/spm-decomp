#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
u8 *func_80130e80(s32);

s32 func_80c736c4(EvtEntry *evt, bool isFirstCall);
s32 func_80c737f8(EvtEntry *evt, bool isFirstCall);
void func_80c738b0(void);

s32 func_80c736c4(EvtEntry *evt, bool isFirstCall) {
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

s32 func_80c737f8(EvtEntry *evt, bool isFirstCall) {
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

void func_80c738b0(void) {
    u8 *mp = (u8 *)marioGetPtr();
    *(f32 *)(mp + 0x64) = -125.0f;
    *(f32 *)(mp + 0xe8) = -125.0f;
    *(f32 *)(mp + 0xf4) = -125.0f;
}
}
