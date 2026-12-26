#include <spm/acdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>

extern "C" {

s32 func_8003f5d8(AcEntry * ac);
s32 func_800df9a8(EvtEntry * entry, bool isFirstCall);
s32 func_800dfa00(EvtEntry * entry, bool isFirstCall);
s32 func_800dfaac(EvtEntry * entry, bool isFirstCall);

s32 func_800df9a8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    AcEntry * ac = acEntry(type);
    ac->name = name;
    return EVT_RET_CONTINUE;
}

s32 func_800dfa00(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    AcEntry * ac = acNameToPtr(name);
    SPM_ASSERT_(43, ac, "ＡＣがみつかりません[ %s ]", name);
    s32 res = func_8003f5d8(ac);
    if (res < 2)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    evtSetValue(entry, args[1], res);
    return EVT_RET_CONTINUE;
}

s32 func_800dfaac(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(entry, entry->pCurData[0]);
    acDelete(acNameToPtr(name));
    return EVT_RET_CONTINUE;
}

}
