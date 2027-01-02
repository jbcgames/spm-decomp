#include <common.h>
#include <evt_cmd.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/system.h>

extern "C" {
void *mapSearchAnmObj(const char *name);
void mapReStartAnimation(const char *name);
}
#ifdef __cplusplus
extern "C" {
#endif
extern f32 reviseAngle(f32 angle);
extern EffEntry *func_800ac9bc(s32 type, f32 x, f32 y, f32 z);
extern void func_800b697c(s32 arg);
extern void func_802497e8(void *arg);
extern u8 lbl_80cf7f10[];
extern u8 lbl_80cf9268[];
extern const char *lbl_80cf9668[];

typedef struct {
    u8 pad0[0xb8];
    f32 xb8;
    u8 pad1[0x48];
    f32 x104;
} Unk00;

void func_80c458fc(Unk00 *arg);
s32 func_80c4595c(EvtEntry *evt, bool isFirstCall);
s32 func_80c459ac(EvtEntry *evt, bool isFirstCall);
s32 func_80c45a50(EvtEntry *evt, bool isFirstCall);
s32 func_80c45acc(EvtEntry *evt, bool isFirstCall);

void func_80c458fc(Unk00 *arg) {
    if (arg->x104 < 90.0f) {
        arg->xb8 = reviseAngle(-60.0f);
    } else {
        arg->xb8 = reviseAngle(-120.0f);
    }
}

s32 func_80c4595c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u16 *obj = (u16 *)mapSearchAnmObj(name);
    if (obj[0] & 0x10) {
        mapReStartAnimation(name);
    }
    return 2;
}

s32 func_80c459ac(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    EffEntry *eff = func_800ac9bc(8, x, y, z);
    effSetName(eff, name);
    return 2;
}

typedef struct {
    u16 x0;
    u16 x2;
    char *x4;
    char *x8;
    char *xc;
    void *x10;
    u32 x14;
    s32 x18;
    char x1c[0x20];
    char x3c[0x20];
    char x5c[0x20];
} RengaWork;

s32 func_80c45a50(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    RengaWork *work = (RengaWork *)evtGetValue(evt, evt->pCurData[0]);
    hitGrpFlagOff(0, work->x8, 4);
    hitGrpFlagOff(0, work->xc, 4);
    evtSetValue(evt, GSWF(536) + work->x18, 1);
    return 2;
}

s32 func_80c45acc(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 i;
    RengaWork *work = (RengaWork *)__memAlloc(1, 0xf80);
    memset(work, 0, 0xf80);
    for (i = 2; i <= 8; i++, work++) {
        sprintf(work->x1c, "renga%d", i);
        sprintf(work->x3c, "A2_renga%d", i);
        sprintf(work->x5c, "A3_renga%d", i);
        if (evtGetValue(evt, GSWF(536) + i) == 0) {
            hitGrpFlagOn(0, work->x3c, 4);
            hitGrpFlagOn(0, work->x5c, 4);
            work->x0 = 7;
            work->x4 = work->x1c;
            work->x8 = work->x3c;
            work->xc = work->x5c;
            work->x10 = lbl_80cf7f10;
            work->x18 = i;
            func_802497e8(work);
        }
    }
    return 2;
}


#ifdef __cplusplus
}
#endif
