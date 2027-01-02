#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/spmario_snd.h>

#ifdef __cplusplus
extern "C" {
#endif

extern s32 lbl_80d682a0[];
extern s32 lbl_80d682b0[];
extern void func_800caf74(s32, f32, f32, f32);

s32 func_80c540d8(EvtEntry * entry, bool isFirstCall);
s32 func_80c5413c(EvtEntry * entry, bool isFirstCall);

s32 func_80c540d8(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * objName = (const char *)evtGetValue(entry, args[0]);
    Vec3 pos;
    (void)isFirstCall;

    mapObjGetPos(objName, &pos);
    func_800caf74(10, pos.x, pos.y, 50.0f + pos.z);
    spsndSFXOn_3D("SFX_MOBJ_DOKAN_BREAK1", &pos);
    return EVT_RET_CONTINUE;
}

s32 func_80c5413c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * objName = (const char *)evtGetValue(entry, args[0]);
    s32 idx = evtGetValue(entry, args[1]);
    u8 * obj = (u8 *)mapGetMapObj(objName);
    u8 * child = *(u8 **)(obj + 0xf0);
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < idx; i++)
    {
        child = *(u8 **)(child + 0xf4);
    }

    evtSetValue(entry, args[2], **(s32 **)(child + 0xc));
    evtSetValue(entry, args[3], lbl_80d682a0[idx]);
    evtSetValue(entry, args[4], lbl_80d682b0[idx]);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
