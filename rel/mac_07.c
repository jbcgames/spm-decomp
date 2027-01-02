#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

#ifdef __cplusplus
extern "C" {

void func_80c49370(void);
s32 func_80c4939c(EvtEntry *entry, bool firstRun);
s32 func_80c493e8(EvtEntry *entry, bool firstRun);

#endif

void func_80c49370(void) {
    MarioWork *mp = marioGetPtr();
    mp->position.z = 100.0f;
}

s32 func_80c4939c(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetFloat(entry, args[0], *(f32 *)((u8 *)mp + 0xd8));
    return EVT_RET_CONTINUE;
}

s32 func_80c493e8(EvtEntry *entry, bool firstRun) {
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
