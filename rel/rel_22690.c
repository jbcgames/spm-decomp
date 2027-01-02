#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern void func_800b6778(f32 a, f32 b, f32 c, f32 d);
extern void func_800b6738(void);

s32 func_80c67f8c(EvtEntry * entry, bool isFirstCall);
s32 func_80c67fcc(EvtEntry * entry, bool isFirstCall);

s32 func_80c67f8c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    f32 v = evtGetFloat(entry, entry->pCurData[0]);
    func_800b6778(v, 0.0f, 0.0f, 0.0f);
    return EVT_RET_CONTINUE;
}

s32 func_80c67fcc(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    func_800b6738();
    return EVT_RET_CONTINUE;
}

}
