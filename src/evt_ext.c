#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void extEntry(const char * a, s32 b, s32 c, s32 d, s32 e);
void extReset(void);
s32 func_800e6f9c(EvtEntry * entry, bool isFirstCall);
s32 func_800e702c(EvtEntry * entry, bool isFirstCall);

s32 func_800e6f9c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * a = (const char *) evtGetValue(entry, args[0]);
    s32 b = evtGetValue(entry, args[1]);
    s32 c = evtGetValue(entry, args[2]);
    s32 d = evtGetValue(entry, args[3]);
    s32 e = evtGetValue(entry, args[4]);
    extEntry(a, b, c, d, e);
    return EVT_RET_CONTINUE;
}

s32 func_800e702c(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    extReset();
    return EVT_RET_CONTINUE;
}

}
