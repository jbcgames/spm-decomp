#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c4a6f0(EvtEntry *entry, bool firstRun);
s32 func_80c4a758(EvtEntry *entry, bool firstRun);

#endif

extern void func_800b697c(s32 arg);

s32 func_80c4a6f0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetValue(entry, args[0], !(mp->position.z > 1150.0f));
    return EVT_RET_CONTINUE;
}

s32 func_80c4a758(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    func_800b697c(val != 0);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
