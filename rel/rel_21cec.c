#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/spmario_snd.h>
#include <wii/mtx.h>

extern "C" {
s32 func_80c675e8(EvtEntry *evt, bool isFirstCall);
s32 func_80c67620(EvtEntry *evt, bool isFirstCall);
s32 func_80c67640(EvtEntry *evt, bool isFirstCall);
s32 func_80c676c8(EvtEntry *evt, bool isFirstCall);
s32 func_80c67768(EvtEntry *evt, bool isFirstCall);
void func_80c67798(s32 camId, void *param);
s32 func_80c67834(EvtEntry *evt, bool isFirstCall);

s32 func_80c675e8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    spsndSFXOn_3D("SFX_MOBJ_BLUE_SWITCH1", (Vec3 *)(*(u8 **)((u8 *)evt + 0x16c) + 0x18));
    return 2;
}

s32 func_80c67620(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    return *(s32 *)(*(u8 **)((u8 *)evt + 0x16c) + 0x24c) != 0 ? 0 : 2;
}

s32 func_80c67640(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    (void)isFirstCall;
    if (!animGroupBaseAsync("OFF_d_maku_l_r_h", 0, NULL)) {
        return 0;
    }
    evtSetValue(evt, args[0], animPoseEntry("OFF_d_maku_l_r_h", 0));
    return 2;
}

s32 func_80c676c8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 id = evtGetValue(evt, args[0]);
    const char *anim = (const char *)evtGetValue(evt, args[1]);
    if (isFirstCall) {
        animPoseSetAnim(id, anim, 1);
        return 0;
    }
    if (animPoseGetLoopTimes(id) >= 1.0f) {
        return 2;
    }
    return 0;
}

s32 func_80c67768(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    animPoseRelease(evtGetValue(evt, evt->pCurData[0]));
    return 2;
}

void func_80c67798(s32 camId, void *param) {
    Mtx34 m;
    s32 id = (s32)param;
    (void)camId;
    PSMTXTrans(m, 0.0f, 60.0f, 110.0f);
    animPoseMain(id);
    animPoseDrawMtx(id, m, 1, 0.0f, 10.0f);
    animPoseDrawMtx(id, m, 2, 0.0f, 10.0f);
    animPoseDrawMtx(id, m, 3, 0.0f, 10.0f);
}

s32 func_80c67834(EvtEntry *evt, bool isFirstCall) {
    s32 id = evtGetValue(evt, evt->pCurData[0]);
    (void)isFirstCall;
    dispEntry(11, 4, 0.0f, func_80c67798, (void *)id);
    return 0;
}
}
