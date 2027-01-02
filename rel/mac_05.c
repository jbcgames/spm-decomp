#include <common.h>
#include <evt_cmd.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c490a8(EvtEntry *entry, bool firstRun);
s32 func_80c49110(void);
s32 func_80c4917c(EvtEntry *entry, bool firstRun);
s32 func_80c491f8(EvtEntry *entry, bool firstRun);

#endif

extern void mapObjGetPos(const char *name, Vec3 *pos);
extern s32 shadowEntry(f32 x, f32 y, f32 z, f32 scale);
extern void shadowSetType(s32 id, s32 type);
extern void shadowFlagOff(s32 id, u32 flag);
extern void func_802497e8(void *arg);
extern u8 lbl_80d14a30[];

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
} MacBoxEntry;

s32 func_80c490a8(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    evtSetValue(entry, args[0], !(mp->position.z > -1150.0f));
    return EVT_RET_CONTINUE;
}

s32 func_80c49110(void) {
    Vec3 pos;
    mapObjGetPos("box_04", &pos);
    s32 id = shadowEntry(pos.x, 0.0f, pos.z, 12.5f);
    shadowSetType(id, 1);
    shadowFlagOff(id, 1);
    return 0;
}

s32 func_80c4917c(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    MacBoxEntry *p = (MacBoxEntry *)evtGetValue(entry, entry->pCurData[0]);
    hitGrpFlagOff(0, p->pA2Name, 4);
    hitGrpFlagOff(0, p->pA3Name, 4);
    evtSetValue(entry, p->id + (s32)0xF8405D9F, 1);
    return EVT_RET_CONTINUE;
}

s32 func_80c491f8(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 i;
    MacBoxEntry *p = (MacBoxEntry *)__memAlloc(1, 0xf80);
    memset(p, 0, 0xf80);

    for (i = 2; i <= 5; i++, p++) {
        sprintf(p->name, "box_%02d", i);
        sprintf(p->a2Name, "A2_box_%02d", i);
        sprintf(p->a3Name, "A3_box_%02d", i);
        if (evtGetValue(entry, i + (s32)0xF8405D9F) == 0) {
            hitGrpFlagOn(0, p->a2Name, 4);
            hitGrpFlagOn(0, p->a3Name, 4);
            p->type = 7;
            p->pName = p->name;
            p->pA2Name = p->a2Name;
            p->pA3Name = p->a3Name;
            p->pEvt = lbl_80d14a30;
            p->id = i;
            func_802497e8(p);
        }
    }
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
