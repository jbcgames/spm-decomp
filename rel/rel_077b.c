#define GXSetTevColorIn GXSetTevColorIn_unused
#include <common.h>
#include <evt_cmd.h>
#include <spm/animdrv.h>
#include <spm/bgdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <msl/string.h>

#undef GXSetTevColorIn

extern "C" {

extern s32 *lbl_80d41048;
extern u8 lbl_80d42e48[];

void extLoadRenderMode(void);
void extLoadVertex(void);
void extLoadTexture(void);
void extLoadTev(void);
void extDraw(void);
void extLoadTextureExit(void);

void animPoseSetDispCallBack2(s32 id, void *func, void *param);
void GXSetTevColorIn(s32, s32, s32, s32, s32);

void *func_800c1838(s32, f32, f32, f32);
void func_800c1938(void *, s32, const char *);
void func_800952fc(void *, f32);
void *func_800af9d8(s32);
void func_800afae0(void *, s32, const char *);

void func_80c4f200(s32 camId, void *param);
void func_80c4f234(void);
s32 func_80c4f258(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f280(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f2c8(EvtEntry *evt, bool isFirstCall);
void func_80c4f2e4(const char *arg0, s32 flag);
s32 func_80c4f350(EvtEntry *evt, bool isFirstCall);
void func_80c4f3bc(u8 *param);
void func_80c4f440(void);
s32 func_80c4f444(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f4b8(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f500(EvtEntry *evt, bool isFirstCall);
void func_80c4f54c(u8 *param0, f32 *out);
s32 func_80c4f594(void *param, s32 groupIdx, s32 arg2);
s32 func_80c4f75c(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f79c(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f808(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f864(EvtEntry *evt, bool isFirstCall);
s32 func_80c4f8d8(EvtEntry *evt, bool isFirstCall);

void func_80c4f200(s32 camId, void *param) {
    (void)camId;
    (void)param;
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();
}

void func_80c4f234(void) {
    dispEntry(5, 7, 0.0f, func_80c4f200, NULL);
}

s32 func_80c4f258(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    if (lbl_80d41048[4] >= lbl_80d41048[1]) {
        return 2;
    }
    return 0;
}

s32 func_80c4f280(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MarioWork *mp = marioGetPtr();
    u16 st = *(u16 *)((u8 *)mp + 0x2c);
    if (st == 0x27 || st == 0x28) {
        return 0;
    }
    return 2;
}

s32 func_80c4f2c8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    *(u16 *)(lbl_80d42e48 + 4) &= ~1;
    return 2;
}

void func_80c4f2e4(const char *arg0, s32 flag) {
    if (flag != 0) {
        func_8004f5c8(arg0);
        func_8008f2a4(arg0);
        func_801c37e4(arg0);
        func_801c3694("zun", arg0);
    } else {
        func_8004f5f0(arg0);
        func_8008f324(arg0);
        func_801c3848(arg0);
    }
}

s32 func_80c4f350(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 val = evtGetFloat(evt, args[1]);
    EffEntry *eff = effNameToPtr(name);
    *(f32 *)((u8 *)(*(void **)((u8 *)eff + 0xc)) + 0x2c) = val;
    return 2;
}

void func_80c4f3bc(u8 *param) {
    s32 stage = *(s32 *)(param + 0x10);
    u32 t = (*(u32 *)((u8 *)gp + 0x14) / 15) % 3;
    switch (t) {
        case 0:
            GXSetTevColorIn(stage - 1, 15, 15, 15, 12);
            break;
        case 1:
            GXSetTevColorIn(stage - 1, 15, 15, 15, 15);
            break;
    }
}

void func_80c4f440(void) {
}

s32 func_80c4f444(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 flag = evtGetValue(evt, evt->pCurData[0]);
    NPCEntry *npc = npcNameToPtr("zun");
    if (flag != 0) {
        animPoseSetDispCallBack2(*(s32 *)((u8 *)npc + 0x44), (void *)func_80c4f3bc, NULL);
    } else {
        animPoseSetDispCallBack2(*(s32 *)((u8 *)npc + 0x44), NULL, NULL);
    }
    return 2;
}

s32 func_80c4f4b8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    void *eff = func_800c1838(0, 0.0f, 0.0f, 0.0f);
    func_800c1938(eff, -1, "zun");
    return 2;
}

s32 func_80c4f500(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    NPCEntry *npc = npcNameToPtr("zun");
    if (animPoseGetLoopTimes(*(s32 *)((u8 *)npc + 0x44)) < 4.0) {
        return 0;
    }
    return 2;
}

void func_80c4f54c(u8 *param0, f32 *out) {
    s32 v = *(s32 *)(param0 + 0x508);
    out[1] = 300.0f;
    out[0] = (f32)(v * -400);
}

s32 func_80c4f594(void *param, s32 groupIdx, s32 arg2) {
    (void)arg2;
    u8 *anim = (u8 *)animGetPtr();
    u8 *pose = *(u8 **)(anim + 0x18);
    u8 *base = *(u8 **)(anim + 0x20);
    u8 *grp = *(u8 **)(base + 0x1a8) + groupIdx * 0x58;
    s32 matIdx = *(s32 *)(grp + 0x48);
    u8 *mat = *(u8 **)(base + 0x14c) + matIdx * 0xa8;

    *(u32 *)(pose + 0xf0) &= ~0x2000;
    *(u8 *)(pose + 0xff) = 255;

    u8 dispMode = *(u8 *)((u8 *)dispGetCurWork() + 1);
    switch (dispMode) {
        case 4:
        case 7:
            if (groupIdx == animPoseGetGroupIdx(*(s32 *)((u8 *)param + 0x44), "antena_naka")) {
                *(u32 *)(pose + 0xf0) |= 0x2000;
                *(u8 *)(pose + 0xfc) = (u8)intplGetValue(11, 190.0f, 46.0f, *(s32 *)((u8 *)gp + 0x14), 10);
                *(u8 *)(pose + 0xfd) = (u8)intplGetValue(11, 255.0f, 61.0f, *(s32 *)((u8 *)gp + 0x14), 10);
                *(u8 *)(pose + 0xfe) = (u8)intplGetValue(11, 0.0f, 5.0f, *(s32 *)((u8 *)gp + 0x14), 10);
                *(u8 *)(pose + 0xff) = 255;
            }
            break;
        case 10:
            if (*(s32 *)(mat + 0xa0) != 3) {
                return 1;
            }
            *(u32 *)(pose + 0xf0) |= 0x2000;
            *(u8 *)(pose + 0xfc) = 255;
            *(u8 *)(pose + 0xfd) = 255;
            *(u8 *)(pose + 0xfe) = 255;
            *(u8 *)(pose + 0xff) = (u8)intplGetValue(11, 0.0f, 255.0f, *(s32 *)((u8 *)gp + 0x14), 60);
            break;
    }
    return 0;
}

s32 func_80c4f75c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    NPCEntry *npc = npcNameToPtr("zun");
    animPoseSetDispCallback(*(s32 *)((u8 *)npc + 0x44), (AnimPoseDisplayCb *)func_80c4f594, npc);
    return 2;
}

s32 func_80c4f79c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 val = evtGetFloat(evt, args[1]);
    EffEntry *eff = effNameToPtr(name);
    func_800952fc(eff, val);
    return 2;
}

s32 func_80c4f808(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    void *eff = func_800af9d8(1);
    func_800afae0(eff, -1, "crystal");
    effSetName((EffEntry *)eff, "kirakira");
    return 2;
}

s32 func_80c4f864(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    s32 res = 0;
    if (marioKeyOffChk()) {
        res = 1;
    }
    if (marioCtrlOffChk()) {
        res = 1;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

s32 func_80c4f8d8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    MarioWork *mp = marioGetPtr();
    u16 st = *(u16 *)((u8 *)mp + 0x2c);
    if (st == 0x47 || st == 0x48 || st == 0x49) {
        return 0;
    }
    if (st == 0x2c || st == 0x2d || st == 0x23) {
        return 0;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (*(u16 *)((u8 *)mp + 0x2c) == 0x19) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    u32 flags = *(u32 *)((u8 *)mp + 4);
    if (flags & 0x4000) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    if (flags & 0x800000) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    struct MarioHits { u8 pad[0x3ec]; HitObj *hits[24]; };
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
        return 2;
    }
    evtSetValue(evt, args[2], 0);
    return 2;
}

}
