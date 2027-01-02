#include <common.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <wii/mtx.h>
#include <msl/string.h>

extern "C" {
typedef struct TreeWork {
    s32 animId[6];
    Vec3 pos[6];
} TreeWork;

extern TreeWork *lbl_80f65870;
extern const char *lbl_80e4a4b8[6];

void func_80c7e938(s32 camId, void *param);
s32 func_80c7ea0c(EvtEntry *evt, bool isFirstCall);
s32 func_80c7ead8(EvtEntry *evt, bool isFirstCall);
s32 func_80c7eb78(EvtEntry *evt, bool isFirstCall);

void func_80c7e938(s32 camId, void *param) {
    s32 i;
    (void)camId;
    (void)param;

    for (i = 0; i < 6; i++) {
        Mtx34 mtx;
        PSMTXTrans(mtx, lbl_80f65870->pos[i].x, lbl_80f65870->pos[i].y, lbl_80f65870->pos[i].z);
        animPoseMain(lbl_80f65870->animId[i]);
        animPoseDrawMtx(lbl_80f65870->animId[i], mtx, 1, 0.0f, 10.0f);
        animPoseDrawMtx(lbl_80f65870->animId[i], mtx, 2, 0.0f, 10.0f);
        animPoseDrawMtx(lbl_80f65870->animId[i], mtx, 3, 0.0f, 10.0f);
    }
}

s32 func_80c7ea0c(EvtEntry *evt, bool isFirstCall) {
    s32 i;
    (void)evt;

    if (isFirstCall) {
        lbl_80f65870 = (TreeWork *)__memAlloc(1, sizeof(TreeWork));
        memset(lbl_80f65870, 0, sizeof(TreeWork));
        for (i = 0; i < 6; i++) {
            lbl_80f65870->animId[i] = animPoseEntry("etc_tree", 0);
            animPoseSetAnim(lbl_80f65870->animId[i], lbl_80e4a4b8[i], 1);
        }
    }
    dispEntry(11, 0, 5000.0f, func_80c7e938, NULL);
    return 0;
}

s32 func_80c7ead8(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;

    evtSetFloat(evt, args[1], lbl_80f65870->pos[idx].x);
    evtSetFloat(evt, args[2], lbl_80f65870->pos[idx].y);
    evtSetFloat(evt, args[3], lbl_80f65870->pos[idx].z);
    return 2;
}

s32 func_80c7eb78(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;

    lbl_80f65870->pos[idx].x = evtGetFloat(evt, args[1]);
    lbl_80f65870->pos[idx].y = evtGetFloat(evt, args[2]);
    lbl_80f65870->pos[idx].z = evtGetFloat(evt, args[3]);
    return 2;
}
}
