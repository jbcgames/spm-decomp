#include <msl/string.h>
#include <spm/evt_seq.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/seqdrv.h>

extern "C" {

s32 evt_seq_set_seq(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 seq = evtGetValue(entry, args[0]);
    const char * p0 = (const char *) evtGetValue(entry, args[1]);
    const char * p1 = (const char *) evtGetValue(entry, args[2]);
    seqSetSeq(seq, p0, p1);
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_seq_wait(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    s32 seq = evtGetValue(entry, entry->pCurData[0]);
    s32 now = seqGetSeq();
    if (now != seq)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_seq_mapchange(EvtEntry * entry, bool isFirstCall)
{
    EvtScriptCode * args = entry->pCurData;
    const char * map = (const char *) evtGetValue(entry, args[0]);
    const char * bero = (const char *) evtGetValue(entry, args[1]);
    if (isFirstCall)
    {
        if (strcmp(map, "GAMEOVER") == 0)
        {
            seqSetSeq(SEQ_GAMEOVER, NULL, NULL);
        }
        else
        {
            seqSetSeq(SEQ_MAPCHANGE, map, bero);
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

}
