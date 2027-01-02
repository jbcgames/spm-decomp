#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario_pouch.h>

extern "C" {
extern u8 *lbl_80f65660;

s32 func_80c72398(EvtEntry *evt, bool isFirstCall);
s32 func_80c7249c(EvtEntry *evt, bool isFirstCall);
s32 func_80c72528(EvtEntry *evt, bool isFirstCall);
s32 func_80c725c0(EvtEntry *evt, bool isFirstCall);
s32 func_80c72620(EvtEntry *evt, bool isFirstCall);
s32 func_80c72680(EvtEntry *evt, bool isFirstCall);
s32 func_80c726b8(EvtEntry *evt, bool isFirstCall);
s32 func_80c72764(EvtEntry *evt, bool isFirstCall);

s32 func_80c72398(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    s32 dmg = evtGetValue(evt, args[1]);
    s32 flags = evtGetValue(evt, args[2]);
    (void)isFirstCall;

    if (flags & 7) {
        *(s32 *)(lbl_80f65660 + idx * 0x18 + 0xc) = flags;
        *(s32 *)(lbl_80f65660 + idx * 0x18 + 0x10) = 3;
    }
    *(s32 *)(lbl_80f65660 + idx * 0x18 + 0x14) -= dmg;
    if (*(s32 *)(lbl_80f65660 + idx * 0x18 + 0x14) <= 0) {
        *(s32 *)(lbl_80f65660 + idx * 0x18 + 0x14) = 0;
        *(u32 *)(lbl_80f65660 + idx * 0x18 + 0xc) |= 0x8000;
    }
    evtSetValue(evt, args[3], *(s32 *)(lbl_80f65660 + idx * 0x18 + 0xc));
    return 2;
}

s32 func_80c7249c(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    s32 val = *(s32 *)(lbl_80f65660 + idx * 0x18 + 0x18);
    (void)isFirstCall;

    if (*(u32 *)(lbl_80f65660 + 0x54) & 0x40) {
        if (val > 0) {
            val /= 2;
        }
        if (val == 0) {
            val = 1;
        }
    }
    evtSetValue(evt, args[1], val);
    return 2;
}

s32 func_80c72528(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 dmg = evtGetValue(evt, args[0]);
    u8 *p;
    (void)isFirstCall;
    evtGetValue(evt, args[1]);
    p = (u8 *)pouchGetPtr();
    *(s32 *)(p + 0xc) -= dmg;
    if (*(s32 *)(p + 0xc) <= 0) {
        *(s32 *)(p + 0xc) = 0;
        *(u32 *)(lbl_80f65660 + 0x54) |= 0x8000;
    }
    evtSetValue(evt, args[2], 0);
    return 2;
}

s32 func_80c725c0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    evtSetValue(evt, args[1], *(s32 *)(lbl_80f65660 + idx * 0x18 + 0x20));
    return 2;
}

s32 func_80c72620(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    evtSetValue(evt, args[1], *(s32 *)(lbl_80f65660 + idx * 0x18 + 0xc));
    return 2;
}

s32 func_80c72680(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    evtSetValue(evt, evt->pCurData[0], *(s32 *)(lbl_80f65660 + 0x54));
    return 2;
}

s32 func_80c726b8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 on = evtGetValue(evt, args[0]);
    s32 idx = evtGetValue(evt, args[1]);
    u32 mask = (u32)evtGetValue(evt, args[2]);
    (void)isFirstCall;
    if (on) {
        *(u32 *)(lbl_80f65660 + idx * 0x18 + 0xc) |= mask;
    } else {
        *(u32 *)(lbl_80f65660 + idx * 0x18 + 0xc) &= ~mask;
    }
    return 2;
}

s32 func_80c72764(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 on = evtGetValue(evt, args[0]);
    u32 mask = (u32)evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (on) {
        *(u32 *)(lbl_80f65660 + 0x54) |= mask;
        if (!(mask & 0x8000)) {
            s32 i;
            for (i = 0; i < 15; i++) {
                if (mask & (1U << i)) {
                    if ((u32)i <= 2) {
                        *(s32 *)(lbl_80f65660 + 0x58 + i * 4) = 1;
                    } else if (i == 5) {
                        *(s32 *)(lbl_80f65660 + 0x58 + i * 4) = 20;
                    } else {
                        *(s32 *)(lbl_80f65660 + 0x58 + i * 4) = 3;
                    }
                }
            }
        }
    } else {
        *(u32 *)(lbl_80f65660 + 0x54) &= ~mask;
    }
    return 2;
}
}
