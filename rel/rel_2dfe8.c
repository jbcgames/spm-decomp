#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {
s32 func_80c738e4(EvtEntry *evt, bool isFirstCall);
s32 func_80c739b0(EvtEntry *evt, bool isFirstCall);
s32 func_80c73a4c(EvtEntry *evt, bool isFirstCall);
s32 func_80c73acc(EvtEntry *evt, bool isFirstCall);
s32 func_80c73b28(EvtEntry *evt, bool isFirstCall);
s32 func_80c73b58(EvtEntry *evt, bool isFirstCall);

s32 func_80c738e4(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 iconId = evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    (void)isFirstCall;

    iconEntry(name, (u16)iconId);
    iconSetPos(name, x, y, z);
    return 2;
}

s32 func_80c739b0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    (void)isFirstCall;

    iconSetPos(name, x, y, z);
    return 2;
}

s32 func_80c73a4c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    u8 *p = (u8 *)iconNameToPtr(name);
    (void)isFirstCall;

    evtSetFloat(evt, args[1], *(f32 *)(p + 0x4));
    evtSetFloat(evt, args[2], *(f32 *)(p + 0x8));
    evtSetFloat(evt, args[3], *(f32 *)(p + 0xc));
    return 2;
}

s32 func_80c73acc(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 flag = evtGetValue(evt, args[1]);
    (void)isFirstCall;

    iconFlagOn(name, (u32)flag);
    return 2;
}

s32 func_80c73b28(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    iconDelete((const char *)evtGetValue(evt, evt->pCurData[0]));
    return 2;
}

s32 func_80c73b58(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 tx = evtGetFloat(evt, args[1]);
    f32 ty = evtGetFloat(evt, args[2]);
    f32 tz = evtGetFloat(evt, args[3]);
    s32 frames = evtGetValue(evt, args[4]);
    f32 speed = evtGetFloat(evt, args[5]);
    f32 grav = evtGetFloat(evt, args[6]);
    u8 *p = (u8 *)iconNameToPtr(name);
    f32 dist = distABf(*(f32 *)(p + 0x4), *(f32 *)(p + 0xc), tx, tz);
    f32 ang = angleABf(*(f32 *)(p + 0x4), *(f32 *)(p + 0xc), tx, tz);
    (void)dist;

    if (isFirstCall) {
        f32 d = distABf(*(f32 *)(p + 0x4), *(f32 *)(p + 0xc), tx, tz);
        f32 dy;
        ang = angleABf(*(f32 *)(p + 0x4), *(f32 *)(p + 0xc), tx, tz);
        dy = ty - *(f32 *)(p + 0x8);
        if (speed == 0.0f) {
            *(s32 *)((u8 *)evt + 0x74) = frames;
        } else {
            *(s32 *)((u8 *)evt + 0x74) = (s32)(d / speed);
            if (*(s32 *)((u8 *)evt + 0x74) == 0) {
                *(s32 *)((u8 *)evt + 0x74) = 20;
            }
        }
        *(f32 *)((u8 *)evt + 0x78) =
            dy / (f32)(*(s32 *)((u8 *)evt + 0x74)) + 0.5f * (grav * (f32)(*(s32 *)((u8 *)evt + 0x74)));
    }
    *(f32 *)(p + 0x4) += speed * (f32)sin(0.017453292f * ang);
    *(f32 *)(p + 0xc) += speed * -(f32)cos(0.017453292f * ang);
    *(f32 *)(p + 0x8) += *(f32 *)((u8 *)evt + 0x78);
    *(f32 *)((u8 *)evt + 0x78) -= grav;
    *(s32 *)((u8 *)evt + 0x74) -= 1;
    if (*(s32 *)((u8 *)evt + 0x74) < 0) {
        *(f32 *)(p + 0x4) = tx;
        *(f32 *)(p + 0x8) = ty;
        *(f32 *)(p + 0xc) = tz;
        return 1;
    }
    return 0;
}
}
