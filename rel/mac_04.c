#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/npcdrv.h>
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {

s32 func_80c48990(EvtEntry *entry, bool firstRun);
s32 func_80c48c2c(EvtEntry *entry, bool firstRun);
s32 func_80c48c88(EvtEntry *entry, bool firstRun);
s32 func_80c48e60(EvtEntry *entry, bool firstRun);
s32 func_80c48fbc(EvtEntry *entry, bool firstRun);

#endif

extern f32 frand(f32 max);
extern void func_8009461c(s32 a, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern char lbl_80f64348[];

s32 func_80c48990(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    s32 arg0 = evtGetValue(entry, args[0]);
    NPCEntry *me = evtNpcNameToPtr_NoAssert(entry, "me");
    NPCEntry *kingyo = evtNpcNameToPtr_NoAssert(entry, "kingyo");
    s32 flip = 0;

    if (me == NULL || kingyo == NULL) {
        evtSetFloat(entry, args[1], 0.0f);
        evtSetFloat(entry, args[2], 0.0f);
        return EVT_RET_CONTINUE;
    }

    f32 dir;
    if (arg0 == 0) {
        dir = 1.0f;
    } else {
        dir = -1.0f;
    }

    f32 kdir;
    if (*(f32 *)((u8 *)kingyo + 0x3b4) < 180.0f) {
        kdir = 1.0f;
    } else {
        kdir = -1.0f;
    }

    f32 kx = *(f32 *)((u8 *)kingyo + 0x2a0) - (0.5f * *(f32 *)((u8 *)kingyo + 0x3a0)) * kdir;
    f32 dist;

    if (dir > 0.0f) {
        if (kdir < 0.0f) {
            flip = 1;
            dist = (f32)fabs(kx - 300.0f) + (f32)fabs(300.0f - *(f32 *)((u8 *)me + 0x2a0));
        } else {
            dist = (f32)fabs(kx - *(f32 *)((u8 *)me + 0x2a0));
        }
    } else {
        if (kdir > 0.0f) {
            flip = 1;
            dist = (f32)fabs(kx - -150.0f) + (f32)fabs(-150.0f - *(f32 *)((u8 *)me + 0x2a0));
        } else {
            dist = (f32)fabs(kx - *(f32 *)((u8 *)me + 0x2a0));
        }
    }

    f32 outX, outSpd;
    if (flip != 0) {
        outX = 1000.0f * dir + *(f32 *)((u8 *)me + 0x2a0);
        outSpd = 20.0f + frand(5.0f);
    } else if (dist <= 0.0f) {
        outX = 30.0f * dir + *(f32 *)((u8 *)me + 0x2a0);
        outSpd = 2.0f;
    } else if (dist < 50.0f) {
        outX = dir * (50.0f + frand(dist - 50.0f)) + *(f32 *)((u8 *)me + 0x2a0);
        outSpd = 15.0f + frand(10.0f);
    } else {
        outX = dir * (50.0f + frand(dist - 50.0f)) + *(f32 *)((u8 *)me + 0x2a0);
        outSpd = 30.0f + frand(10.0f);
    }

    evtSetFloat(entry, args[1], outX);
    evtSetFloat(entry, args[2], outSpd);
    return EVT_RET_CONTINUE;
}

s32 func_80c48c2c(EvtEntry *entry, bool firstRun) {
    (void)entry;
    (void)firstRun;
    NPCEntry *npc = npcNameToPtr("kingyo");
    func_8009461c(0, *(f32 *)((u8 *)npc + 0x2a0), 390.0f, *(f32 *)((u8 *)npc + 0x2a8), 0.2f, 0.2f, 0.2f);
    return EVT_RET_CONTINUE;
}

s32 func_80c48c88(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    s32 gsw0 = evtGetValue(NULL, (s32)0xF5DE0180);
    const char *name;
    f32 scale, x, y, z;

    if (gsw0 < 0xae) {
        scale = 20.0f;
        name = "n_kingyo";
    } else if (gsw0 < 0xdd) {
        scale = 25.0f;
        name = "n_kingyo2";
    } else if (gsw0 < 0x11f) {
        scale = 38.0f;
        name = "n_kingyo3";
    } else if (gsw0 < 0x162) {
        scale = 55.0f;
        name = "n_kingyo4";
    } else {
        scale = 80.0f;
        name = "n_kingyo5";
    }

    z = 0.0f;
    if (gsw0 < 0xae) {
        x = -100.0f;
        y = 350.0f;
    } else if (gsw0 < 0x1a5) {
        x = -100.0f;
        y = 50.0f - 0.5f * scale;
    } else {
        x = -30.0f;
        y = 30.0f;
    }

    evtSetValue(entry, args[0], (s32)name);
    evtSetFloat(entry, args[1], scale);
    evtSetFloat(entry, args[2], scale);
    evtSetFloat(entry, args[3], x);
    evtSetFloat(entry, args[4], y);
    evtSetFloat(entry, args[5], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c48e60(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtScriptCode *args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);
    sprintf(lbl_80f64348, "kokingyo%d", idx);
    f32 scale = 20.0f;
    f32 x = -70.0f + (-50.0f + frand(40.0f));
    f32 y = 50.0f - 7.5f * (f32)(idx + 1);
    f32 z = -1.0f;

    evtSetValue(entry, args[1], (s32)lbl_80f64348);
    evtSetFloat(entry, args[2], scale);
    evtSetFloat(entry, args[3], scale);
    evtSetFloat(entry, args[4], x);
    evtSetFloat(entry, args[5], y);
    evtSetFloat(entry, args[6], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c48fbc(EvtEntry *entry, bool firstRun) {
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
    }

    evtSetValue(entry, args[1], res);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
