#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/item_data.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c49428(EvtEntry *entry, bool firstRun);
s32 func_80c49458(EvtEntry *entry, bool firstRun);
s32 func_80c494f0(EvtEntry *entry, bool firstRun);
s32 func_80c49570(EvtEntry *entry, bool firstRun);
void func_80c495fc(void);
s32 func_80c49688(EvtEntry *entry, bool firstRun);

#endif

extern void func_800b58c0(EffEntry *eff);

typedef struct {
    const char *name;
    const char *model;
} MacNPCEntry;

extern MacNPCEntry lbl_80d17a90[];

s32 func_80c49428(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    func_800b58c0(effNameToPtr("mapreverse"));
    return EVT_RET_CONTINUE;
}

s32 func_80c49458(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    MacNPCEntry *p = lbl_80d17a90;

    while (p != NULL) {
        if (strcmp(p->name, "writer1") == 0) {
            if (val == 0) {
                p->model = "n_sakka";
                break;
            } else {
                p->model = "n_sakka2";
                break;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c494f0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    s32 res;

    if (mp->position.z > 2050.0f) {
        res = 0;
    } else if (mp->position.z > 1750.0f) {
        res = 1;
    } else {
        res = 2;
    }

    evtSetValue(entry, args[0], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c49570(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    NPCEntry *npc = evtNpcNameToPtr(entry, name);
    *(f32 *)((u8 *)npc + 0x3c8) = (f32)val;
    return EVT_RET_CONTINUE;
}

void func_80c495fc(void) {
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

s32 func_80c49688(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    const char *msg = msgSearch(itemDataTable[id].nameMsg);
    evtSetValue(entry, args[1], (s32)msg);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
