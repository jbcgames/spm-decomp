#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c4a794(EvtEntry *entry, bool firstRun);
s32 func_80c4a7fc(EvtEntry *entry, bool firstRun);
s32 func_80c4a848(EvtEntry *entry, bool firstRun);

#endif

s32 func_80c4a794(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetValue(entry, args[0], !(mp->position.z > -50.0f));
    return EVT_RET_CONTINUE;
}

s32 func_80c4a7fc(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetFloat(entry, args[0], *(f32 *)((u8 *)mp + 0xd8));
    return EVT_RET_CONTINUE;
}

s32 func_80c4a848(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    if (marioKeyOffChk() == 0 && marioCtrlOffChk() == 0) {
        return EVT_RET_CONTINUE;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
