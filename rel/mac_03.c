#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c487dc(EvtEntry *entry, bool firstRun);
void func_80c48940(void);

#endif

extern const char *lbl_80d11f48[][5];

s32 func_80c487dc(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 kind = evtGetValue(entry, entry->pCurData[0]);
    s32 flags[8] = {
        (s32)0xFAA2B580,
        (s32)0xFAA2B581,
        (s32)0xFAA2B582,
        (s32)0xFAA2B583,
        (s32)0xFAA2B584,
        (s32)0xFAA2B585,
        (s32)0xFAA2B586,
        (s32)0xFAA2B587,
    };

    if ((kind >= 0 && kind < 8) == 0) {
        __assert("mac_03.c", 225, "kind >= 0 && kind < 8");
    }

    s32 flag = flags[kind];
    const char *grp0 = lbl_80d11f48[kind][0];
    const char *grp1 = lbl_80d11f48[kind][1];

    if (evtGetValue(NULL, flag) == 0) {
        mapGrpFlagOff(0, grp0, 1);
        mapGrpFlagOn(0, grp1, 1);
        evtSetValue(NULL, flag, 1);
    } else {
        mapGrpFlagOn(0, grp0, 1);
        mapGrpFlagOff(0, grp1, 1);
        evtSetValue(NULL, flag, 0);
    }
    return EVT_RET_CONTINUE;
}

void func_80c48940(void) {
    MarioWork *mp = marioGetPtr();
    f32 z;
    if (mp->position.z < 0.0f) {
        z = -125.0f;
    } else {
        z = 125.0f;
    }
    mp->position.z = z;
    *(f32 *)((u8 *)mp + 0xe8) = z;
    *(f32 *)((u8 *)mp + 0xf4) = z;
}

#ifdef __cplusplus
}
#endif
