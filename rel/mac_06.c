#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c49308(EvtEntry *entry, bool firstRun);

#endif

s32 func_80c49308(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetValue(entry, args[0], !(mp->position.z < 1150.0f));
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
