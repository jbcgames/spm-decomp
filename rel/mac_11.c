#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#define animPoseSetFlagF0On animPoseSetFlagF0On_unused
#define animPoseSetFlagF0Off animPoseSetFlagF0Off_unused
#include <spm/animdrv.h>
#undef animPoseSetFlagF0On
#undef animPoseSetFlagF0Off
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_fairy.h>
#include <spm/evt_guide.h>
#include <spm/evt_npc.h>
#define hitGetName hitGetName_unused
#include <spm/hitdrv.h>
#undef hitGetName
#include <spm/hud.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c498cc(EvtEntry *entry, bool firstRun);
s32 func_80c49990(EvtEntry *entry, bool firstRun);
s32 func_80c49a40(EvtEntry *entry, bool firstRun);
struct Mac11Cam;
void func_80c49bc8(s32 mode, struct Mac11Cam *cam);
void func_80c49c6c(s32 mode, struct Mac11Cam *cam);
s32 func_80c49d18(EvtEntry *entry, bool firstRun);
void func_80c49eb0(s32 mode, struct Mac11Cam *cam);
s32 func_80c49fa0(EvtEntry *entry, bool firstRun);
s32 func_80c49ff0(EvtEntry *entry, bool firstRun);
const char *func_80c4a070(const char *name);
s32 func_80c4a140(EvtEntry *entry, bool firstRun);
s32 func_80c4a1cc(EvtEntry *entry, bool firstRun);
s32 func_80c4a1f0(EvtEntry *entry, bool firstRun);
s32 func_80c4a248(EvtEntry *entry, bool firstRun);
void func_80c4a26c(void);
s32 func_80c4a314(EvtEntry *entry, bool firstRun);

#endif

extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern void *guideGetWork(void);
extern const char *hitGetName(void *hit);
extern f32 mapGetPlayDuration(const char *name);
extern u16 *mapSearchAnmObj(const char *name);
extern void mapReStartAnimation(const char *name);
extern s32 func_80171e10(void);
extern void func_80171eac(s32 arg);
extern void func_800b6738(void);

typedef struct {
    u32 flags;
    const char *name;
    u8 pad08[0xc];
    const char *map;
    const char *door;
} Mac11Door;

typedef struct {
    u8 pad0[0xc];
    const char *name;
    u8 pad1[0x34];
    void *x44;
    u8 pad2[0x10];
} Mac11Unk58;

typedef struct Mac11Cam {
    u32 flags;
    u8 pad04[0x15c];
    f32 x160;
    u8 pad164[0x8];
    f32 x16c;
    u8 pad170[0x2c];
    f32 x19c;
    f32 x1a0;
    f32 x1a4;
    f32 x1a8;
    f32 x1ac;
    f32 x1b0;
} Mac11Cam;

extern Mac11Door lbl_80d1af00;
extern Mac11Unk58 lbl_80d1b1f8[4];
extern u8 lbl_80d1b140[];

s32 func_80c498cc(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    switch (val) {
        case 0:
            lbl_80d1af00.map = "ls1_01";
            lbl_80d1af00.door = "doa1_l";
            break;
        case 1:
            lbl_80d1af00.door = NULL;
            lbl_80d1af00.map = "ls2_01";
            break;
        case 2:
            lbl_80d1af00.door = NULL;
            lbl_80d1af00.map = "ls3_01";
            break;
        case 3:
            lbl_80d1af00.door = NULL;
            lbl_80d1af00.map = "ls4_01";
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c49990(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    Mac11Unk58 *p = lbl_80d1b1f8;
    for (u32 i = 0; i < 4; i++, p++) {
        if (strcmp(p->name, "ie_02_doa") == 0) {
            if (val == 0) {
                p->x44 = lbl_80d1b140;
            } else {
                p->x44 = NULL;
            }
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c49a40(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    s32 arg0 = evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    s32 dur;
    f32 ratio;

    if (arg0 == 0) {
        dur = 4000;
        if (arg1 != 0) {
            f32 playDur = mapGetPlayDuration("ereve3_03");
            s32 limit = 4500;
            if (playDur >= (f32)limit) {
                ratio = (playDur - (f32)limit) / playDur;
            } else {
                ratio = 1.0f;
            }
        } else {
            ratio = 0.0f;
        }
    } else {
        dur = 2000;
        if (arg1 != 0) {
            ratio = 0.0f;
        } else {
            f32 playDur = mapGetPlayDuration("ereve4_03");
            s32 limit = 2500;
            if (playDur >= (f32)limit) {
                ratio = (playDur - (f32)limit) / playDur;
            } else {
                ratio = 1.0f;
            }
        }
    }

    evtSetFloat(entry, args[2], ratio);
    evtSetValue(entry, args[3], dur);
    evtSetValue(entry, args[4], 500);
    return EVT_RET_CONTINUE;
}

void func_80c49bc8(s32 mode, Mac11Cam *cam) {
    MarioWork *mp = marioGetPtr();
    if (mode == 0) {
        f32 x = mp->position.x;
        cam->x1a8 = x;
        cam->x19c = x;
        if (mp->position.y < 1000.0f) {
            f32 y = mp->position.y + 100.0f;
            cam->x1ac = y;
            cam->x1a0 = y;
        } else {
            f32 y = mp->position.y + 76.0f;
            cam->x1ac = y;
            cam->x1a0 = y;
        }
        cam->x1b0 = -116.0f;
        cam->x1a4 = 544.0f;
    }
}

void func_80c49c6c(s32 mode, Mac11Cam *cam) {
    MarioWork *mp = marioGetPtr();
    if (mode == 0) {
        f32 x = mp->position.x;
        cam->x1a8 = x;
        cam->x19c = x;
        if (mp->position.y < 1000.0f) {
            f32 y = mp->position.y + 100.0f;
            cam->x1ac = y;
            cam->x1a0 = y;
            cam->x16c = y;
            cam->x160 = y;
        } else {
            f32 y = mp->position.y + 76.0f;
            cam->x1ac = y;
            cam->x1a0 = y;
        }
        cam->x1b0 = -116.0f;
        cam->x1a4 = 544.0f;
    }
}

s32 func_80c49d18(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    s32 on = evtGetValue(entry, entry->pCurData[0]);
    if (on != 0) {
        MarioWork *mp = marioGetPtr();
        for (s32 i = 0; i < 5; i++) {
            s32 id = ((s32 *)((u8 *)mp + 0x24c))[i];
            if (id != -1) {
                animPoseSetFlagF0On(id, 0x20000000);
            }
        }
        animPoseSetFlagF0On(*(s32 *)((u8 *)guideGetWork() + 8), 0x20000000);
        u8 *fairies = (u8 *)fairyGetEntries();
        s32 num = fairyGetNum();
        for (s32 i = 0; i < num; i++) {
            s32 id = *(s32 *)(fairies + i * 0xd0 + 0xc);
            if (id != -1) {
                animPoseSetFlagF0On(id, 0x20000000);
            }
        }
        mapGrpFlagOn(0, "tou", 0x20000000);
        mapGrpFlagOn(0, "ereve_04", 0x20000000);
    } else {
        MarioWork *mp = marioGetPtr();
        for (s32 i = 0; i < 5; i++) {
            s32 id = ((s32 *)((u8 *)mp + 0x24c))[i];
            if (id != -1) {
                animPoseSetFlagF0Off(id, 0x20000000);
            }
        }
        animPoseSetFlagF0Off(*(s32 *)((u8 *)guideGetWork() + 8), 0x20000000);
        u8 *fairies = (u8 *)fairyGetEntries();
        s32 num = fairyGetNum();
        for (s32 i = 0; i < num; i++) {
            s32 id = *(s32 *)(fairies + i * 0xd0 + 0xc);
            if (id != -1) {
                animPoseSetFlagF0Off(id, 0x20000000);
            }
        }
        mapGrpFlagOff(0, "tou", 0x20000000);
        mapGrpFlagOff(0, "ereve_04", 0x20000000);
    }
    return EVT_RET_CONTINUE;
}

void func_80c49eb0(s32 mode, Mac11Cam *cam) {
    MarioWork *mp = marioGetPtr();
    if (mode >= 0 && mode < 2) {
        if ((mp->flags & 0x20000) || func_80171e10() == 3 || func_80171e10() == 4) {
            void *hit = *(void **)((u8 *)mp + 0x1d8);
            if (hit != NULL) {
                if (strncmp(hitGetName(hit), "A2_tou_oti", 10) == 0 ||
                    strncmp(hitGetName(*(void **)((u8 *)mp + 0x1d8)), "A3_tou_oti", 10) == 0) {
                    if (mp->position.y < 1500.0f) {
                        func_80171eac(1);
                    }
                    cam->flags |= 0x400;
                }
            }
        }
    }
}

s32 func_80c49fa0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    const char *name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    if (*mapSearchAnmObj(name) & 0x10) {
        mapReStartAnimation(name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c49ff0(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    MarioWork *mp = marioGetPtr();
    s32 res;

    if (mp->position.z < 100.0f) {
        res = 0;
    } else if (mp->position.z < 1400.0f) {
        res = 1;
    } else {
        res = 2;
    }

    evtSetValue(entry, args[0], res);
    return EVT_RET_CONTINUE;
}

const char *func_80c4a070(const char *name) {
    s8 ch = marioGetPtr()->character;
    if (ch == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "T_9C";
        }
        if (strcmp(name, "T_1") == 0) {
            return "T_9B";
        }
    } else if (ch == 2) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1C";
        }
        if (strcmp(name, "T_1") == 0) {
            return "T_1C";
        }
    }
    return name;
}

s32 func_80c4a140(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    NPCEntry *npc = evtNpcNameToPtr(entry, name);
    *(f32 *)((u8 *)npc + 0x3c8) = (f32)val;
    return EVT_RET_CONTINUE;
}

s32 func_80c4a1cc(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    hudHide();
    return EVT_RET_CONTINUE;
}

s32 func_80c4a1f0(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    if (strcmp(lbl_80d1af00.name, "doa6_l") == 0) {
        lbl_80d1af00.flags |= 0x200;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4a248(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    func_800b6738();
    return EVT_RET_CONTINUE;
}

void func_80c4a26c(void) {
    MarioWork *mp = marioGetPtr();
    f32 z = mp->position.z;
    if (z >= 300.0f) {
        f32 nz = 250.0f;
        mp->position.z = nz;
        *(f32 *)((u8 *)mp + 0xe8) = nz;
        *(f32 *)((u8 *)mp + 0xf4) = nz;
    } else {
        s32 idx = *(s32 *)((u8 *)mp + 0x1550);
        f32 *bounds = *(f32 **)((u8 *)mp + 0x1554);
        f32 minZ = bounds[idx * 2];
        f32 maxZ = bounds[idx * 2 + 1];
        f32 nz;
        if (fabs(z - minZ) < fabs(z - maxZ)) {
            nz = minZ + 30.0f;
        } else {
            nz = maxZ - 30.0f;
        }
        mp->position.z = nz;
        *(f32 *)((u8 *)mp + 0xe8) = nz;
        *(f32 *)((u8 *)mp + 0xf4) = nz;
    }
}

s32 func_80c4a314(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    NPCEntry *npc = evtNpcNameToPtr(entry, name);
    *(f32 *)((u8 *)npc + 0x3c8) = (f32)val;
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
