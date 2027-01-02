#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>

extern "C" {

extern const f32 lbl_80cbc27c[];
extern const Vec3 lbl_80cbbda0;

void *func_8009738c(s32, f32, f32, f32, f32);
void func_800974fc(void *);
s32 func_80146f0c(void);
s32 func_8014680c(void);
f32 func_801318f8(void);

s32 func_80c50f6c(EvtEntry *evt, bool isFirstCall);
s32 func_80c51024(EvtEntry *evt, bool isFirstCall);
s32 func_80c510c4(EvtEntry *evt, bool isFirstCall);

s32 func_80c50f6c(EvtEntry *evt, bool isFirstCall) {
    NPCEntry *npc = evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, evt->pCurData[0]));
    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
    }
    if (*(s32 *)((u8 *)evt + 0x74) == 0) {
        func_800974fc(func_8009738c(
            0,
            *(f32 *)((u8 *)npc + 0x2a0),
            lbl_80cbc27c[0x48 / 4] + *(f32 *)((u8 *)npc + 0x2a4),
            *(f32 *)((u8 *)npc + 0x2a8),
            lbl_80cbc27c[0]
        ));
        *(s32 *)((u8 *)evt + 0x74) = irand(100) + 60;
    }
    *(s32 *)((u8 *)evt + 0x74) -= 1;
    return 0;
}

s32 func_80c51024(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MarioWork *mp = marioGetPtr();
    if (*(s32 *)((u8 *)mp + 0x1c4) != 0 && *(u16 *)((u8 *)mp + 0x2c) == 4 && *(f32 *)((u8 *)mp + 0x50) == lbl_80cbc27c[0x0c / 4]) {
        return 2;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_80146f0c()) {
        return 0;
    }
    return func_8014680c() ? 2 : 0;
}

s32 func_80c510c4(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    MarioWork *mp = marioGetPtr();
    s32 res = 0;
    if (*(s32 *)((u8 *)mp + 0x1c4) != 0) {
        Vec3 target = lbl_80cbbda0;
        Vec3 p;
        p.x = target.x;
        p.y = target.y;
        p.z = target.z;
        if (distABf(p.x, p.y, *(f32 *)((u8 *)mp + 0x5c), *(f32 *)((u8 *)mp + 0x60) + lbl_80cbc27c[0x10 / 4] * func_801318f8()) < lbl_80cbc27c[0x18 / 4]) {
            res = 1;
        }
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

}
