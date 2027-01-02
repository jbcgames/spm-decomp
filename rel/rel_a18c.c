#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

s32 func_8014701c(void);

struct MarioHits {
    u8 pad[0x3ec];
    HitObj *hits[24];
};

s32 func_80c4fa88(EvtEntry *evt, bool isFirstCall);
s32 func_80c4fc84(EvtEntry *evt, bool isFirstCall);

s32 func_80c4fa88(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    MarioWork *mp = marioGetPtr();

    if (!func_8014701c()) {
        return 0;
    }

    u16 st = *(u16 *)((u8 *)mp + 0x2c);
    if (st == 0x2c || st == 0x2d) {
        return 0;
    }

    if (*(u32 *)((u8 *)mp + 0x4) & 0x4000) {
        evtSetValue(evt, args[2], 0);
        evtSetValue(evt, (s32)0xfe363c89, 0);
        return 2;
    }
    if (*(u32 *)((u8 *)mp + 0x4) & 0x800000) {
        evtSetValue(evt, args[2], 0);
        evtSetValue(evt, (s32)0xfe363c89, 0);
        return 2;
    }

    s32 i;
    for (i = 0; i < *(s32 *)((u8 *)mp + 0x44c); i++) {
        if (((struct MarioHits *)mp)->hits[i] != NULL) {
            if (strcmp(name1, hitGetName(((struct MarioHits *)mp)->hits[i])) == 0 ||
                strcmp(name2, hitGetName(((struct MarioHits *)mp)->hits[i])) == 0) {
                break;
            }
        }
    }

    if (i < *(s32 *)((u8 *)mp + 0x44c)) {
        evtSetValue(evt, args[2], 1);
        evtSetValue(evt, (s32)0xfe363c89, 10);
        return 2;
    }

    if (evtGetValue(evt, (s32)0xfe363c89) > 0) {
        evtSetValue(evt, args[2], 1);
        evtSetValue(evt, (s32)0xfe363c89, evtGetValue(evt, (s32)0xfe363c89) - 1);
        return 2;
    }

    evtSetValue(evt, args[2], 0);
    evtSetValue(evt, (s32)0xfe363c89, 0);
    return 2;
}

s32 func_80c4fc84(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetFloat(evt, args[0], *(f32 *)((u8 *)mp + 0xd8));
    return 2;
}

}
