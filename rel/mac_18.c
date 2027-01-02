#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/windowdrv.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c4a888(EvtEntry *entry, bool firstRun);
s32 func_80c4a934(EvtEntry *entry, bool firstRun);
s32 func_80c4a9cc(EvtEntry *entry, bool firstRun);
void func_80c4aa4c(void);
s32 func_80c4aad8(EvtEntry *entry, bool firstRun);
s32 func_80c4ab64(EvtEntry *entry, bool firstRun);
s32 func_80c4ab88(EvtEntry *entry, bool firstRun);
s32 func_80c4abd8(void);

#endif

extern void func_800b6948(void);

typedef struct {
    u8 pad0[0xc];
    const char *name;
    u8 pad1[0x34];
    void *x44;
    u8 pad2[0x10];
} Mac18Unk58;

typedef struct {
    const char *name;
    const char *model;
} Mac18NPCEntry;

extern Mac18Unk58 lbl_80d26510[5];
extern u8 lbl_80d26500[];
extern Mac18NPCEntry lbl_80d278a8[];

s32 func_80c4a888(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    Mac18Unk58 *p = lbl_80d26510;
    for (u32 i = 0; i < 5; i++, p++) {
        if (strcmp(p->name, "ie_15_doa") == 0) {
            if (val == 0) {
                p->x44 = NULL;
            } else {
                p->x44 = lbl_80d26500;
            }
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4a934(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    Mac18NPCEntry *p = lbl_80d278a8;

    while (p != NULL) {
        if (strcmp(p->name, "writer1") == 0) {
            if (val == 0) {
                p->model = "n_sakka2";
                break;
            } else {
                p->model = "n_sakka";
                break;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4a9cc(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    s32 res;

    if (mp->position.z < -2050.0f) {
        res = 0;
    } else if (mp->position.z < -1750.0f) {
        res = 1;
    } else {
        res = 2;
    }

    evtSetValue(entry, args[0], res);
    return EVT_RET_CONTINUE;
}

void func_80c4aa4c(void) {
    MarioWork *mp = marioGetPtr();
    s32 idx = *(s32 *)((u8 *)mp + 0x1550);
    f32 *bounds = *(f32 **)((u8 *)mp + 0x1554);
    f32 minZ = bounds[idx * 2];
    f32 maxZ = bounds[idx * 2 + 1];
    f32 z = mp->position.z;

    if (fabs(z - minZ) < fabs(z - maxZ)) {
        z = minZ + 30.0f;
    } else {
        z = maxZ - 30.0f;
    }

    mp->position.z = z;
    *(f32 *)((u8 *)mp + 0xe8) = z;
    *(f32 *)((u8 *)mp + 0xf4) = z;
}

s32 func_80c4aad8(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    NPCEntry *npc = evtNpcNameToPtr(entry, name);
    *(f32 *)((u8 *)npc + 0x3c8) = (f32)val;
    return EVT_RET_CONTINUE;
}

s32 func_80c4ab64(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    func_800b6948();
    return EVT_RET_CONTINUE;
}

s32 func_80c4ab88(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    WindowEntry *win = windowGetPointer(*(s32 *)((u8 *)entry + 0x170));
    *(s16 *)((u8 *)win + 6) = (s16)val;
    return EVT_RET_CONTINUE;
}

s32 func_80c4abd8(void) {
    return 0;
}

#ifdef __cplusplus
}
#endif
