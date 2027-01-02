#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {
extern EvtScriptCode lbl_80d74f08[];
u8 *func_80130e80(s32);
s32 func_80c559d0(EvtEntry *evt, bool isFirstCall);
s32 func_80c55a94(EvtEntry *evt, bool isFirstCall);
void func_80c55b30(s32 arg0, u8 *arg1);
s32 func_80c55b60(EvtEntry *evt, bool isFirstCall);

s32 func_80c559d0(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 *args = (s32 *)evt->pCurData;
    u8 *wp = (u8 *)npcGetWorkPtr();
    s32 num = *(s32 *)(wp + 4);
    u8 *np = *(u8 **)(wp + 8);
    f32 maxVal = -1000.0f;
    u8 *best = NULL;

    for (s32 i = 0; i < num; i++, np += 0x748) {
        if ((*(u32 *)(np + 8) & 1) && *(s32 *)(np + 0x49c) == 0x5d) {
            if (best == NULL || *(f32 *)(np + 0x2a0) > maxVal) {
                best = np;
                maxVal = *(f32 *)(np + 0x2a0);
            }
        }
    }

    if (best == NULL) {
        evtSetValue(evt, args[0], 0);
    } else {
        evtSetValue(evt, args[0], (s32)(best + 0x24));
    }
    return 2;
}

s32 func_80c55a94(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *wp = (u8 *)npcGetWorkPtr();
    u8 *np = *(u8 **)(wp + 8);

    for (s32 i = 0; i < *(s32 *)(wp + 4); i++, np += 0x748) {
        if ((*(u32 *)(np + 8) & 1) && *(s32 *)(np + 0x49c) == 0x5d) {
            EvtEntry *e = evtEntry(lbl_80d74f08, 0, 0x20);
            *(s32 *)((u8 *)e + 0x98) = (s32)(np + 0x24);
        }
    }
    return 2;
}

void func_80c55b30(s32 arg0, u8 *arg1) {
    if (arg0 == 0) {
        *(f32 *)(arg1 + 0x1ac) = 140.0f;
        *(f32 *)(arg1 + 0x1a0) = 140.0f;
        *(f32 *)(arg1 + 0x1a4) = 850.0f + *(f32 *)(arg1 + 0x1b0);
    }
}

s32 func_80c55b60(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 *args = (s32 *)evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    f32 dx = evtGetFloat(evt, args[2]);
    evtGetFloat(evt, args[3]);
    f32 dz = evtGetFloat(evt, args[4]);

    u8 *p = func_80130e80(0);
    if (p == NULL) {
        return 2;
    }
    if (*(HitObj **)(p + 0x30) == NULL) {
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
