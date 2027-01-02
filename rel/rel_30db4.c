#include <common.h>
#include <spm/animdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/os.h>
#include <msl/string.h>

extern "C" {
void func_80095288(EffEntry *, u8);
void func_800952d8(EffEntry *, s32);
void func_80095258(EffEntry *, f32 *, f32 *, f32 *);
void func_80095244(EffEntry *, f32, f32, f32);

s32 func_80c766b0(EvtEntry *evt, bool isFirstCall);
s32 func_80c76714(EvtEntry *evt, bool isFirstCall);
const char *func_80c76944(const char *name);
s32 func_80c769ac(EvtEntry *evt, bool isFirstCall);
const char *func_80c769f0(void *unused, const char *name);
const char *func_80c76a64(void *unused, const char *name);
const char *func_80c76ad8(void *unused, const char *name);
const char *func_80c76b4c(void *unused, const char *name);
const char *func_80c76bc0(void *unused, const char *name);
const char *func_80c76c34(const char *name);

s32 func_80c766b0(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    s32 alpha = evtGetValue(evt, args[0]);
    EffEntry *eff = effNameToPtr("heart");
    (void)isFirstCall;
    func_80095288(eff, (u8)alpha);
    func_800952d8(eff, 7);
    return 2;
}

s32 func_80c76714(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    f32 h = evtGetFloat(evt, args[3]);
    s32 dur = evtGetValue(evt, args[4]);
    EffEntry *eff = effNameToPtr("heart");
    f32 curX, curY, curZ;
    s32 elapsed;

    if (isFirstCall) {
        f32 a, b;
        func_80095258(eff, &curX, &curY, &curZ);
        *(f32 *)((u8 *)evt + 0x80) = curX;
        a = -4.0f * h;
        f32 sy = curY;
        *(f32 *)((u8 *)evt + 0x84) = sy;
        *(f32 *)((u8 *)evt + 0x88) = curZ;
        b = (y - sy) - a;
        *(s64 *)((u8 *)evt + 0x190) = *(s64 *)((u8 *)evt + 0x0);
        *(f32 *)((u8 *)evt + 0x78) = a;
        *(f32 *)((u8 *)evt + 0x7c) = b;
    }

    elapsed = (s32)((*(u32 *)((u8 *)evt + 0x4) - *(u32 *)((u8 *)evt + 0x194)) / (((*(u32 *)0x800000f8) >> 2) / 1000));
    if (elapsed < dur) {
        f32 t = (f32)elapsed / (f32)dur;
        curX = intplGetValue(0, *(f32 *)((u8 *)evt + 0x80), x, elapsed, dur);
        curZ = intplGetValue(0, *(f32 *)((u8 *)evt + 0x88), z, elapsed, dur);
        curY = t * (*(f32 *)((u8 *)evt + 0x78) * t + *(f32 *)((u8 *)evt + 0x7c)) + *(f32 *)((u8 *)evt + 0x84);
        func_80095244(eff, curX, curY, curZ);
        return 0;
    }
    func_80095244(eff, x, y, z);
    return 2;
}

const char *func_80c76944(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}

s32 func_80c769ac(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)npcNameToPtr((const char *)evtGetValue(evt, args[0]));
    u8 *pose = (u8 *)animPoseGetAnimPosePtr(*(s32 *)(npc + 0x44));
    (void)isFirstCall;
    *(u32 *)pose &= ~0x7000;
    return 2;
}

const char *func_80c769f0(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_6";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_6";
}

const char *func_80c76a64(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_2b";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_2";
}

const char *func_80c76ad8(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_5";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_5";
}

const char *func_80c76b4c(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_9";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_9";
}

const char *func_80c76bc0(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_3b";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_3";
}

const char *func_80c76c34(const char *name) {
    u8 *mp = (u8 *)marioGetPtr();
    if (strcmp(name, "S_1") == 0) {
        return "S_5";
    }
    if (strcmp(name, "T_1") == 0) {
        switch (*((s8 *)mp + 0x38)) {
            case 0:
                return "T_1";
            case 1:
                return "T_1D";
            case 2:
                return "T_1K";
            case 3:
                return "T_12";
        }
    }
    return name;
}
}
