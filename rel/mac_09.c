#include <common.h>
#include <evt_cmd.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c496f0(EvtEntry *entry, bool firstRun);
s32 func_80c49740(EvtEntry *entry, bool firstRun);
s32 func_80c497bc(EvtEntry *entry, bool firstRun);

#endif

extern u16 *mapSearchAnmObj(const char *name);
extern void mapReStartAnimation(const char *name);
extern void func_802497e8(void *arg);
extern u8 lbl_80d1a6b0[];

typedef struct {
    u16 type;
    u16 pad02;
    char *pName;
    char *pA2Name;
    char *pA3Name;
    void *pEvt;
    u32 pad14;
    s32 id;
    char name[32];
    char a2Name[32];
    char a3Name[32];
} MacRengaEntry;

s32 func_80c496f0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    const char *name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    if (*mapSearchAnmObj(name) & 0x10) {
        mapReStartAnimation(name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c49740(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    MacRengaEntry *p = (MacRengaEntry *)evtGetValue(entry, entry->pCurData[0]);
    hitGrpFlagOff(0, p->pA2Name, 4);
    hitGrpFlagOff(0, p->pA3Name, 4);
    evtSetValue(entry, p->id + (s32)0xF8405DA3, 1);
    return EVT_RET_CONTINUE;
}

s32 func_80c497bc(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 i;
    MacRengaEntry *p = (MacRengaEntry *)__memAlloc(1, 0xf80);
    memset(p, 0, 0xf80);

    for (i = 2; i <= 16; i++, p++) {
        sprintf(p->name, "renga%d", i);
        sprintf(p->a2Name, "A2_renga%d", i);
        sprintf(p->a3Name, "A3_renga%d", i);
        if (evtGetValue(entry, i + (s32)0xF8405DA3) == 0) {
            hitGrpFlagOn(0, p->a2Name, 4);
            hitGrpFlagOn(0, p->a3Name, 4);
            p->type = 7;
            p->pName = p->name;
            p->pA2Name = p->a2Name;
            p->pA3Name = p->a3Name;
            p->pEvt = lbl_80d1a6b0;
            p->id = i;
            func_802497e8(p);
        }
    }
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
