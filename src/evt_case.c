#include <msl/string.h>
#define func_8005adec _hdr_func_8005adec
#define func_8005ae08 _hdr_func_8005ae08
#define func_8005ae24 _hdr_func_8005ae24
#define func_8005ae64 _hdr_func_8005ae64
#include <spm/casedrv.h>
#undef func_8005adec
#undef func_8005ae08
#undef func_8005ae24
#undef func_8005ae64
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void func_8005adec(s32 id);
void func_8005ae08(s32 id);
void func_8005ae24(void);
void func_8005ae64(void);

s32 func_800e0ca4(EvtEntry * entry, bool isFirstCall);
s32 func_800e0d78(s32 caseType, s32 flag, const char * name, const char * name2,
                  EvtScriptCode * script, s32 * lw);
s32 func_800e0dfc(EvtEntry * entry, bool isFirstCall);
s32 func_800e0e24(EvtEntry * entry, bool isFirstCall);
s32 func_800e0eb0(EvtEntry * entry, bool isFirstCall);
s32 func_800e0f30(EvtEntry * entry, bool isFirstCall);
s32 func_800e0f70(EvtEntry * entry, bool isFirstCall);

s32 func_800e0ca4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 caseType = evtGetValue(entry, args[0]);
    s32 flag = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    const char * name2 = (const char *) evtGetValue(entry, args[3]);
    EvtScriptCode * script = (EvtScriptCode *) evtGetValue(entry, args[4]);
    CaseEntDef def;
    CaseEntDef * p = &def;
    if (flag != 0)
    {
        caseType |= 0x8000;
    }
    p->flags = (u16) caseType;
    p->name = name;
    p->name2 = name2;
    *(u32 *) p->unknown_0xc = 0;
    p->script = script;
    p->scriptPriority = 0;
    memcpy(p->lw, entry->lw, sizeof(p->lw));
    s32 id = caseEntry(p);
    if (args[5] != 0)
    {
        evtSetValue(entry, args[5], id);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0d78(s32 caseType, s32 flag, const char * name, const char * name2,
                  EvtScriptCode * script, s32 * lw)
{
    CaseEntDef def;
    CaseEntDef * p = &def;
    if (flag != 0)
    {
        caseType |= 0x8000;
    }
    p->flags = (u16) caseType;
    p->name = name;
    p->name2 = name2;
    *(u32 *) p->unknown_0xc = 0;
    p->script = script;
    p->scriptPriority = 0;
    if (lw != NULL)
    {
        memcpy(p->lw, lw, sizeof(p->lw));
    }
    else
    {
        memset(p->lw, 0, sizeof(p->lw));
    }
    return caseEntry(p);
}

s32 func_800e0dfc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    caseDelete(entry->casedrvId);
    return EVT_RET_CONTINUE;
}

s32 func_800e0e24(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 keepEvt = evtGetValue(entry, args[0]);
    s32 id = evtGetValue(entry, args[1]);
    if (keepEvt == 0)
    {
        CaseEntry * cp = caseIdToPtr(id);
        if (cp != NULL && evtCheckID(cp->evtId))
        {
            evtDeleteID(cp->evtId);
        }
    }
    caseDelete(id);
    return EVT_RET_CONTINUE;
}

s32 func_800e0eb0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 idx = evtGetValue(entry, args[1]);
    s32 val = evtGetValue(entry, args[2]);
    CaseEntry * cp = caseIdToPtr(id);
    cp->lw[idx] = val;
    return EVT_RET_CONTINUE;
}

s32 func_800e0f30(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    s32 id = evtGetValue(entry, entry->pCurData[0]);
    if (id == -1)
    {
        func_8005ae24();
    }
    else
    {
        func_8005adec(id);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0f70(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    s32 id = evtGetValue(entry, entry->pCurData[0]);
    if (id == -1)
    {
        func_8005ae64();
    }
    else
    {
        func_8005ae08(id);
    }
    return EVT_RET_CONTINUE;
}

}
