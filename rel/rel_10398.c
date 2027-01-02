#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {
void *func_800a4fb4(s32, s32, f32, f32, f32, f32);
void effSoftDelete(void *);
u8 *func_80130e80(s32);
s32 func_80c55c94(EvtEntry *evt, bool isFirstCall);
s32 func_80c55e50(EvtEntry *evt, bool isFirstCall);
s32 func_80c55f24(EvtEntry *evt, bool isFirstCall);
s32 func_80c55f58(EvtEntry *evt, bool isFirstCall);

s32 func_80c55c94(EvtEntry *evt, bool isFirstCall) {
    s32 *args = (s32 *)evt->pCurData;
    f32 x = (f32)evtGetValue(evt, args[0]);
    f32 y = (f32)evtGetValue(evt, args[1]);
    f32 z = (f32)evtGetValue(evt, args[2]);

    if (isFirstCall) {
        *(void **)((u8 *)evt + 0x74) = func_800a4fb4(0, 0, x, y, z, 1.0f);
        *(s32 *)((u8 *)evt + 0x78) = 0;
        *(s32 *)((u8 *)evt + 0x7c) = 240;
        *(f32 *)((u8 *)evt + 0x80) = 0.0f;
    }

    switch (*(s32 *)((u8 *)evt + 0x78)) {
    case 0:
        *(f32 *)((u8 *)evt + 0x80) += 0.05f;
        if (*(f32 *)((u8 *)evt + 0x80) > 1.0f) {
            *(f32 *)((u8 *)evt + 0x80) = 1.0f;
            *(s32 *)((u8 *)evt + 0x78) += 1;
        }
        break;
    case 1:
        *(s32 *)((u8 *)evt + 0x7c) -= 1;
        if (*(s32 *)((u8 *)evt + 0x7c) < 0) {
            *(s32 *)((u8 *)evt + 0x78) += 1;
        }
        break;
    case 2:
        *(f32 *)((u8 *)evt + 0x80) -= 0.01f;
        if (*(f32 *)((u8 *)evt + 0x80) < 0.0f) {
            effSoftDelete(*(void **)((u8 *)evt + 0x74));
            return 2;
        }
        break;
    }
    return 0;
}

s32 func_80c55e50(EvtEntry *evt, bool isFirstCall) {
    s32 *args = (s32 *)evt->pCurData;
    u8 *mp = (u8 *)marioGetPtr();

    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = *(s32 *)(mp + 0x200);
        *(s32 *)((u8 *)evt + 0x7c) = 0;
    }

    if (++*(s32 *)((u8 *)evt + 0x74) > 60) {
        evtSetValue(evt, args[0], 1);
        return 2;
    }

    if (*(s32 *)((u8 *)evt + 0x78) != *(s32 *)(mp + 0x200)) {
        if (++*(s32 *)((u8 *)evt + 0x7c) > 30) {
            evtSetValue(evt, args[0], 0);
            return 2;
        }
    } else {
        *(s32 *)((u8 *)evt + 0x7c) = 0;
    }
    return 0;
}

s32 func_80c55f24(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *mobj = (u8 *)mobjNameToPtr("b_05");
    *(s32 *)(mobj + 0x24c) = 99;
    return 2;
}

s32 func_80c55f58(EvtEntry *evt, bool isFirstCall) {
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
