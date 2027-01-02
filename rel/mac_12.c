#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c4a3a0(EvtEntry *entry, bool firstRun);

#endif

s32 func_80c4a3a0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    s32 res = 0;

    if (name != NULL) {
        if (strcmp(name, "A2_yuka_01") == 0) {
            res = 1;
        }
        if (strcmp(name, "A2_yuka_02") == 0) {
            res = 1;
        }
        if (strcmp(name, "A3_yuka_01") == 0) {
            res = 1;
        }
        if (strcmp(name, "A3_yuka_02") == 0) {
            res = 1;
        }
        if (strcmp(name, "A3_yuka_03") == 0) {
            res = 1;
        }
    }

    evtSetValue(entry, args[1], res);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
