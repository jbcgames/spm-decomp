#define frand _unused_frand

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef frand

extern "C" {

extern f32 frand(f32 max);

s32 func_80c6bf88(EvtEntry * entry, bool isFirstCall);

s32 func_80c6bf88(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 minVal = evtGetValue(entry, args[0]);
    s32 maxVal = evtGetValue(entry, args[1]);
    f32 r = frand((f32)(maxVal - minVal));
    evtSetFloat(entry, args[2], (f32)minVal + r);
    return 2;
}

}
