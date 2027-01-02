#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/memory.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    s32 animPoseId;
    s32 state;
} RelCtrlWork;

extern RelCtrlWork * lbl_80f644c0;
extern void func_80040eb4(s32 id, Mtx34 * mtx, GXColor * color);

void func_80c4cd5c(s32 camId, void * param);
s32 func_80c4cde8(EvtEntry * entry, bool isFirstCall);
s32 func_80c4d028(EvtEntry * entry, bool isFirstCall);

void func_80c4cd5c(s32 camId, void * param)
{
    (void)camId;
    (void)param;

    if (lbl_80f644c0->animPoseId != -1)
    {
        Mtx34 mtx;
        PSMTXTrans(mtx, 0.0f, -50.0f, 0.0f);
        GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
        func_80040eb4(lbl_80f644c0->animPoseId, &mtx, &color);
    }
}

s32 func_80c4cde8(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;

    if (isFirstCall)
    {
        lbl_80f644c0 = (RelCtrlWork *)__memAlloc(HEAP_MAP, sizeof(RelCtrlWork));
        memset(lbl_80f644c0, 0, sizeof(RelCtrlWork));
        lbl_80f644c0->animPoseId = -1;
    }

    switch (lbl_80f644c0->state)
    {
        case 0:
            if (animGroupBaseAsync("n_controler", 0, NULL) != 0)
            {
                lbl_80f644c0->animPoseId = animPoseEntry("n_controler", 0);
                animPoseSetAnim(lbl_80f644c0->animPoseId, "O_1", true);
                lbl_80f644c0->state++;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(lbl_80f644c0->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(lbl_80f644c0->animPoseId, "A_2", true);
            lbl_80f644c0->state++;
            break;
        case 2:
            if (animPoseGetLoopTimes(lbl_80f644c0->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(lbl_80f644c0->animPoseId, "A_2", true);
            break;
        case 3:
            if (animPoseGetLoopTimes(lbl_80f644c0->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(lbl_80f644c0->animPoseId, "C_1", true);
            lbl_80f644c0->state++;
            break;
        case 4:
            if (animPoseGetLoopTimes(lbl_80f644c0->animPoseId) < 1.0f)
                break;
            animPoseRelease(lbl_80f644c0->animPoseId);
            __memFree(HEAP_MAP, lbl_80f644c0);
            return EVT_RET_CONTINUE;
    }

    dispEntry(0, 4, 0.0f, func_80c4cd5c, NULL);
    dispEntry(11, 4, 0.0f, func_80c4cd5c, NULL);
    return 0;
}

s32 func_80c4d028(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    lbl_80f644c0->state = 3;
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
