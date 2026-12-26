#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void offscreenEntry(const char * name);
void func_800353c4(const char * name);
s32 offscreenNameToId(const char * name);
s32 func_80035478(s32 id, u16 * x0, u16 * y0, u16 * x1, u16 * y1);
s32 evt_offscreen_entry(EvtEntry * entry, bool isFirstCall);
s32 evt_offscreen_delete(EvtEntry * entry, bool isFirstCall);
s32 func_8010c504(EvtEntry * entry, bool isFirstCall);

s32 evt_offscreen_entry(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    offscreenEntry((const char *) evtGetValue(entry, entry->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_offscreen_delete(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    func_800353c4((const char *) evtGetValue(entry, entry->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 func_8010c504(EvtEntry * entry, bool isFirstCall)
{
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    EvtVar var1 = args[1];
    EvtVar var2 = args[2];
    EvtVar var3 = args[3];
    EvtVar var4 = args[4];
    s32 id = offscreenNameToId(name);
    u16 x0 = 0;
    u16 y0 = 0;
    u16 x1 = 0;
    u16 y1 = 0;
    if (isFirstCall)
    {
        entry->tempS[0] = 5;
    }
    s32 ret = func_80035478(id, &x0, &y0, &x1, &y1);
    entry->tempS[0]--;
    if (ret == 0 && entry->tempS[0] != 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    evtSetValue(entry, var1, x0);
    evtSetValue(entry, var2, y0);
    evtSetValue(entry, var3, x1 - x0);
    evtSetValue(entry, var4, y1 - y0);
    return EVT_RET_CONTINUE;
}

}
