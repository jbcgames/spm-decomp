#define dispCalcZ dispCalcZ_unused
#define GXSetLineWidth GXSetLineWidth_unused
#define PSMTXConcat PSMTXConcat_unused
#define PSMTXRotRad PSMTXRotRad_unused
#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXRotRad
#undef PSMTXConcat
#undef GXSetLineWidth
#include <wii/os.h>
#define animPoseSetFlagF0On animPoseSetFlagF0On_unused
#define animPoseSetFlagF0Off animPoseSetFlagF0Off_unused
#include <spm/animdrv.h>
#undef animPoseSetFlagF0On
#undef animPoseSetFlagF0Off
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#undef dispCalcZ
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_fairy.h>
#include <spm/evt_guide.h>
#include <spm/evt_npc.h>
#define hitGetName hitGetName_unused
#include <spm/hitdrv.h>
#undef hitGetName
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern void *guideGetWork(void);
extern const char *hitGetName(void *hit);
extern void offscreenEntry(const char *name);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void GXSetLineWidth(u8 width, s32 texOffsets);
extern f32 dispCalcZ(Vec3 *pos);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern void *mapSearchAnmObj(const char *name);
extern void mapReStartAnimation(const char *name);
extern f32 mapGetPlayDuration(const char *name);
extern void mapObjGetPos(const char *name, Vec3 *pos);
extern void func_800b697c(s32 arg);
extern f32 reviseAngle(f32 angle);
extern EffEntry *func_800af9d8(s32 type);
extern void func_800afaec(EffEntry *eff, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern s32 func_80171e10(void);
extern void func_80171eac(s32 arg);
extern void func_800b6738(void);
extern void func_800b6864(f32 a, f32 b, f32 c, f32 d);
extern void func_80153978(s8 id, s32 a, s32 *x, s32 *y, s32 *w, s32 *h, s32 b);
extern void func_800354d8(const char *name, s32 a);
extern void func_80068358(const char *name, const char *a, const char *b, f32 x, f32 y, f32 w, f32 h);
extern void func_800691c0(const char *a, const char *b);
extern void func_80069284(const char *a, void *cb);
extern void *func_800352cc(const char *name);
extern s32 func_8006958c(const char *name);
extern void func_80069334(const char *a, const char *b);
extern void func_80069420(const char *name);
extern void func_800698ac(const char *name);
extern void func_800353c4(const char *name);
extern void func_80154bf4(void);
extern EffEntry *func_800acc54(s32 type);
extern s32 func_800accd4(EffEntry *eff);

extern u8 lbl_80cf9268[];
extern const char *lbl_80cf9668[];
extern u8 lbl_80cfebb8[];
extern s32 lbl_80cfeec4[];
extern s32 lbl_80cfeee0[];
extern s32 lbl_80cfeefc[];
extern s32 lbl_80cfef18[];

typedef struct {
    u32 flags;
    Vec3 pos;
    f32 scale;
    f32 w;
    f32 h;
} Mac02Beam;

extern Mac02Beam *lbl_80f64340;

typedef struct {
    u8 pad0[0xc];
    const char *name;
    u8 pad1[0x34];
    s32 x44;
    u8 pad2[0x10];
} Unk58;

typedef struct {
    u8 pad0[0xb8];
    f32 xb8;
    u8 pad1[0x48];
    f32 x104;
} UnkAngle;

typedef struct {
    u8 pad0[0x160];
    f32 x160;
    u8 pad1[0x8];
    f32 x16c;
    u8 pad2[0x2c];
    f32 x19c;
    f32 x1a0;
    f32 x1a4;
    f32 x1a8;
    f32 x1ac;
    f32 x1b0;
} UnkCam;

typedef struct {
    u32 x0;
    const char *x4;
    u32 x8;
    s32 xc;
    s32 x10;
    s32 x14;
    s32 x18;
    u32 x1c;
} MapDoorDesc;

s32 func_80c45bdc(EvtEntry *evt, bool isFirstCall);
void func_80c45c6c(void);
s32 func_80c45c70(void);
s32 func_80c45c78(EvtEntry *evt, bool isFirstCall);
s32 func_80c45cec(EvtEntry *evt, bool isFirstCall);
s32 func_80c45d3c(EvtEntry *evt, bool isFirstCall);
s32 func_80c45dd4(EvtEntry *evt, bool isFirstCall);
s32 func_80c45e54(EvtEntry *evt, bool isFirstCall);
s32 func_80c45e90(EvtEntry *evt, bool isFirstCall);
s32 func_80c45fb8(EvtEntry *evt, bool isFirstCall);
void func_80c46148(s32 arg0, UnkCam *arg1);
void func_80c461ec(s32 arg0, UnkCam *arg1);
s32 func_80c46298(EvtEntry *evt, bool isFirstCall);
s32 func_80c46430(EvtEntry *evt, bool isFirstCall);
s32 func_80c464c4(EvtEntry *evt, bool isFirstCall);
void func_80c46554(UnkAngle *arg);
s32 func_80c465b0(EvtEntry *evt, bool isFirstCall);
s32 func_80c46648(EvtEntry *evt, bool isFirstCall);
s32 func_80c46970(EvtEntry *evt, bool isFirstCall);
s32 func_80c46a70(EvtEntry *evt, bool isFirstCall);
s32 func_80c46b28(EvtEntry *evt, bool isFirstCall);
s32 func_80c46c80(EvtEntry *evt, bool isFirstCall);
s32 func_80c46d94(EvtEntry *evt, bool isFirstCall);
void func_80c46e14(s32 arg0, u32 *arg1);
s32 func_80c46f04(EvtEntry *evt, bool isFirstCall);
s32 func_80c46f28(EvtEntry *evt, bool isFirstCall);
s32 func_80c46fc4(EvtEntry *evt, bool isFirstCall);
s32 func_80c47034(EvtEntry *evt, bool isFirstCall);
s32 func_80c47098(EvtEntry *evt, bool isFirstCall);
s32 func_80c47310(EvtEntry *evt, bool isFirstCall);
s32 func_80c4741c(EvtEntry *evt, bool isFirstCall);
const char *func_80c474dc(const char *name);
const char *func_80c47530(const char *name);
const char *func_80c475b4(const char *name);
const char *func_80c47684(const char *name);
const char *func_80c47754(const char *name);
const char *func_80c47808(const char *name);

void func_80c47870(s32 camId, void *param);
void func_80c47b18(s32 camId, void *param);
s32 func_80c47ecc(EvtEntry *evt, bool isFirstCall);
s32 func_80c47f0c(EvtEntry *evt, bool isFirstCall);
s32 func_80c47f50(EvtEntry *evt, bool isFirstCall);
s32 func_80c48134(EvtEntry *evt, bool isFirstCall);
s32 func_80c48188(EvtEntry *evt, bool isFirstCall);
const char *func_80c4830c(const char *name);
const char *func_80c48390(const char *name);
const char *func_80c483f8(const char *name);
const char *func_80c484b4(const char *name);
const char *func_80c48584(const char *name);
const char *func_80c48654(const char *name);
s32 func_80c486bc(EvtEntry *evt, bool isFirstCall);
s32 func_80c486f8(EvtEntry *evt, bool isFirstCall);
void func_80c48734(void);

s32 func_80c45bdc(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    Unk58 *p = (Unk58 *)lbl_80cf9268;
    u32 i;
    for (i = 0; i < 4; i++, p++) {
        if (strcmp(p->name, "ie_02_doa") == 0) {
            p->x44 = val;
            return 2;
        }
    }
    return 2;
}

void func_80c45c6c(void) {
}

s32 func_80c45c70(void) {
    return 0;
}

s32 func_80c45c78(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    MobjEntry *mobj = mobjNameToPtrNoAssert("mon_lock");
    if (mobj != NULL) {
        if (val != 0) {
            mobj->flag0 &= ~0x4000;
        } else {
            mobj->flag0 |= 0x4000;
        }
    }
    return 2;
}

s32 func_80c45cec(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u16 *obj = (u16 *)mapSearchAnmObj(name);
    if (obj[0] & 0x10) {
        mapReStartAnimation(name);
    }
    return 2;
}

s32 func_80c45d3c(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    u32 i;
    for (i = 0; i < 16; i++) {
        MobjEntry *mobj = mobjNameToPtrNoAssert(lbl_80cf9668[i]);
        if (mobj != NULL) {
            if (val != 0) {
                mobj->flag0 &= ~0x4000;
            } else {
                mobj->flag0 |= 0x4000;
            }
        }
    }
    return 2;
}

s32 func_80c45dd4(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    f32 z = marioGetPtr()->position.z;
    s32 res;
    if (z < 100.0f) {
        res = 0;
    } else if (z < 1400.0f) {
        res = 1;
    } else {
        res = 2;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

s32 func_80c45e54(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    func_800b697c(val != 0);
    return 2;
}

s32 func_80c45e90(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 count;
    if (evtGetValue(NULL, -90000000 + 5) != 0) {
        evtSetValue(evt, args[0], 0);
        return 2;
    }
    count = 0;
    if (evtGetValue(NULL, -90000000 + 0) != 0) {
        count = 1;
    }
    if (evtGetValue(NULL, -90000000 + 1) == 0) {
        count++;
    }
    if (evtGetValue(NULL, -90000000 + 2) != 0) {
        count++;
    }
    if (evtGetValue(NULL, -90000000 + 3) == 0) {
        count++;
    }
    if (evtGetValue(NULL, -90000000 + 4) != 0) {
        count++;
    }
    if (count >= 5) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

s32 func_80c45fb8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);
    s32 time;
    f32 ratio;
    s32 wait = 500;
    switch (a) {
    case 0:
        time = 4000;
        if (b != 0) {
            f32 dur = mapGetPlayDuration("ereve3_03");
            s32 tot = time + wait;
            if (dur >= (f32)tot) {
                ratio = (dur - (f32)tot) / dur;
            } else {
                ratio = 1.0f;
            }
        } else {
            ratio = 0.0f;
        }
        break;
    default:
        time = 2000;
        if (b != 0) {
            ratio = 0.0f;
        } else {
            f32 dur = mapGetPlayDuration("ereve4_03");
            s32 tot = time + wait;
            if (dur >= (f32)tot) {
                ratio = (dur - (f32)tot) / dur;
            } else {
                ratio = 1.0f;
            }
        }
        break;
    }
    evtSetFloat(evt, args[2], ratio);
    evtSetValue(evt, args[3], time);
    evtSetValue(evt, args[4], wait);
    return 2;
}

void func_80c46148(s32 arg0, UnkCam *arg1) {
    MarioWork *mw = marioGetPtr();
    switch (arg0) {
    case 0:
        f32 x = mw->position.x;
        arg1->x1a8 = x;
        arg1->x19c = x;
        if (mw->position.y < 1000.0f) {
            f32 y = mw->position.y + 101.0f;
            arg1->x1ac = y;
            arg1->x1a0 = y;
        } else {
            f32 y = mw->position.y + 76.0f;
            arg1->x1ac = y;
            arg1->x1a0 = y;
        }
        arg1->x1b0 = -116.0f;
        arg1->x1a4 = 544.0f;
        break;
    }
}

void func_80c461ec(s32 arg0, UnkCam *arg1) {
    MarioWork *mw = marioGetPtr();
    switch (arg0) {
    case 0:
        f32 x = mw->position.x;
        arg1->x1a8 = x;
        arg1->x19c = x;
        if (mw->position.y < 1000.0f) {
            f32 y = mw->position.y + 101.0f;
            arg1->x1ac = y;
            arg1->x1a0 = y;
            arg1->x16c = y;
            arg1->x160 = y;
        } else {
            f32 y = mw->position.y + 76.0f;
            arg1->x1ac = y;
            arg1->x1a0 = y;
        }
        arg1->x1b0 = -116.0f;
        arg1->x1a4 = 544.0f;
        break;
    }
}

s32 func_80c46298(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    if (evtGetValue(evt, evt->pCurData[0]) != 0) {
        u8 *mw = (u8 *)marioGetPtr();
        s32 i;
        u8 *fairies;
        s32 num;
        for (i = 0; i < 5; i++) {
            s32 id = *(s32 *)(mw + 0x24c + i * 4);
            if (id != -1) {
                animPoseSetFlagF0On(id, 0x20000000);
            }
        }
        animPoseSetFlagF0On(*(s32 *)((u8 *)guideGetWork() + 8), 0x20000000);
        fairies = (u8 *)fairyGetEntries();
        num = fairyGetNum();
        for (i = 0; i < num; i++) {
            s32 id = *(s32 *)(fairies + i * 0xd0 + 0xc);
            if (id != -1) {
                animPoseSetFlagF0On(id, 0x20000000);
            }
        }
        mapGrpFlagOn(0, "tou", 0x20000000);
        mapGrpFlagOn(0, "ereve_04", 0x20000000);
    } else {
        u8 *mw = (u8 *)marioGetPtr();
        s32 i;
        u8 *fairies;
        s32 num;
        for (i = 0; i < 5; i++) {
            s32 id = *(s32 *)(mw + 0x24c + i * 4);
            if (id != -1) {
                animPoseSetFlagF0Off(id, 0x20000000);
            }
        }
        animPoseSetFlagF0Off(*(s32 *)((u8 *)guideGetWork() + 8), 0x20000000);
        fairies = (u8 *)fairyGetEntries();
        num = fairyGetNum();
        for (i = 0; i < num; i++) {
            s32 id = *(s32 *)(fairies + i * 0xd0 + 0xc);
            if (id != -1) {
                animPoseSetFlagF0Off(id, 0x20000000);
            }
        }
        mapGrpFlagOff(0, "tou", 0x20000000);
        mapGrpFlagOff(0, "ereve_04", 0x20000000);
    }
    return 2;
}

s32 func_80c46430(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 *npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, name);
    if (npc != NULL) {
        if (val != 0) {
            animPoseSetFlagF0Off(*(s32 *)(npc + 0x44), 0x60000000);
        } else {
            animPoseSetFlagF0On(*(s32 *)(npc + 0x44), 0x60000000);
        }
    }
    return 2;
}

s32 func_80c464c4(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 *mobj = (u8 *)mobjNameToPtrNoAssert(name);
    if (mobj != NULL) {
        if (val != 0) {
            animPoseSetFlagF0Off(*(s32 *)(mobj + 0x48), 0x60000000);
        } else {
            animPoseSetFlagF0On(*(s32 *)(mobj + 0x48), 0x60000000);
        }
    }
    return 2;
}

void func_80c46554(UnkAngle *arg) {
    if (arg->x104 < 90.0f) {
        arg->xb8 = reviseAngle(-60.0f);
    } else {
        arg->xb8 = reviseAngle(-120.0f);
    }
}

s32 func_80c465b0(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 a = evtGetValue(evt, args[1]);
    s32 b = evtGetValue(evt, args[2]);
    MapDoorDesc *p = (MapDoorDesc *)lbl_80cfebb8;
    u32 i;
    for (i = 0; i < 7; i++, p++) {
        if (strcmp(name, p->x4) == 0) {
            p->x14 = a;
            p->x18 = b;
            break;
        }
    }
    return 2;
}

s32 func_80c46648(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    const char *door = (const char *)evtGetValue(evt, args[0]);
    s32 sub = evtGetValue(evt, args[1]);
    const char *mapname = NULL;
    const char *bero = NULL;
    if (strcmp(door, "doa6_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "he1_01";
            bero = "doa1_l";
            break;
        case 1:
            mapname = "he2_01";
            break;
        case 2:
            mapname = "he3_01";
            break;
        case 3:
            mapname = "he4_01";
            break;
        }
    } else if (strcmp(door, "doa8_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "mi1_01";
            bero = "doa2_l";
            break;
        case 1:
            mapname = "mi2_01";
            break;
        case 2:
            mapname = "mi3_01";
            break;
        case 3:
            mapname = "mi4_01";
            break;
        }
    } else if (strcmp(door, "doa9_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "ta1_01";
            bero = "doa3_l";
            break;
        case 1:
            mapname = "ta2_01";
            break;
        case 2:
            mapname = "ta3_01";
            break;
        case 3:
            mapname = "ta4_01";
            break;
        }
    } else if (strcmp(door, "doa10_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "sp1_01";
            bero = "doa4_l";
            break;
        case 1:
            mapname = "sp2_01";
            break;
        case 2:
            mapname = "sp3_01";
            break;
        case 3:
            mapname = "sp4_01";
            break;
        }
    } else if (strcmp(door, "doa11_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "gn1_01";
            bero = "doa5_l";
            break;
        case 1:
            mapname = "gn2_01";
            break;
        case 2:
            mapname = "gn3_01";
            break;
        case 3:
            mapname = "gn4_01";
            break;
        }
    } else if (strcmp(door, "doa12_l") == 0) {
        if (evtGetValue(NULL, GSW(0)) < 0x1a5) {
            mapname = "wa1_27";
            bero = "doa5_l";
        } else {
            mapname = "wa1_01";
            bero = "doa5_l";
        }
    } else if (strcmp(door, "doa13_l") == 0) {
        switch (sub) {
        case 0:
            mapname = "an1_01";
            bero = "doa7_l";
            break;
        case 1:
            mapname = "an2_01";
            break;
        case 2:
            mapname = "an3_01";
            break;
        case 3:
            mapname = "an4_01";
            break;
        }
    }
    if (mapname == NULL) {
        __assert2("mac_02.c", 0xea8, "mapname", "evt_mapdoor_get_start_map() door:%s", door);
    }
    evtSetValue(evt, args[2], (s32)mapname);
    evtSetValue(evt, args[3], (s32)bero);
    return 2;
}

s32 func_80c46970(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 index = evtGetValue(evt, args[0]);
    MapDoorDesc *p;
    if ((index >= 0 && (u32)index < 7) == false) {
        __assert("mac_02.c", 0xf20, "index >= 0 && index < (sizeof(mapdoor_desc)/sizeof(mapdoor_desc[0]))");
    }
    p = &((MapDoorDesc *)lbl_80cfebb8)[index];
    evtSetValue(evt, args[1], (s32)p->x4);
    evtSetValue(evt, args[2], p->xc);
    evtSetValue(evt, args[3], p->x10);
    evtSetValue(evt, args[4], lbl_80cfeec4[index]);
    evtSetValue(evt, args[5], lbl_80cfeee0[index]);
    return 2;
}

s32 func_80c46a70(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 index = evtGetValue(evt, args[0]);
    if ((index >= 0 && (u32)index < 7) == false) {
        __assert("mac_02.c", 0xf3a, "index >= 0 && index < (sizeof(mapdoor_desc)/sizeof(mapdoor_desc[0]))");
    }
    evtSetValue(evt, args[1], lbl_80cfeefc[index]);
    evtSetValue(evt, args[2], lbl_80cfef18[index]);
    return 2;
}

s32 func_80c46b28(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 stg = evtGetValue(evt, args[0]);
    s32 res = 0;
    switch (stg) {
    case 0:
        if (evtGetValue(NULL, GSW(0)) >= 0x36) res = 1;
        break;
    case 1:
        if (evtGetValue(NULL, GSW(0)) >= 0x60) res = 1;
        break;
    case 2:
        if (evtGetValue(NULL, GSW(0)) >= 0x7e) res = 1;
        break;
    case 3:
        if (evtGetValue(NULL, GSW(0)) >= 0xae) res = 1;
        break;
    case 4:
        if (evtGetValue(NULL, GSW(0)) >= 0xdd) res = 1;
        break;
    case 5:
        if (evtGetValue(NULL, GSW(0)) >= 0x11f) res = 1;
        break;
    case 6:
        if (evtGetValue(NULL, GSW(0)) >= 0x162) res = 1;
        break;
    }
    evtSetValue(evt, args[1], res);
    return 2;
}

s32 func_80c46c80(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    s32 stg = evtGetValue(evt, args[0]);
    const char *a = NULL;
    const char *b = NULL;
    switch (stg) {
    case 0:
        a = "mac_door_stg1";
        b = "mac_door_stg1_01";
        break;
    case 1:
        a = "mac_door_stg2";
        b = "mac_door_stg2_01";
        break;
    case 2:
        a = "mac_door_stg3";
        b = "mac_door_stg3_01";
        break;
    case 3:
        a = "mac_door_stg4";
        b = "mac_door_stg4_01";
        break;
    case 4:
        a = "mac_door_stg5";
        b = "mac_door_stg5_01";
        break;
    case 5:
        a = "mac_door_stg6";
        b = "mac_door_stg6_01";
        break;
    case 6:
        a = "mac_door_stg7";
        b = "mac_door_stg7_01";
        break;
    }
    evtSetValue(evt, args[1], (s32)a);
    evtSetValue(evt, args[2], (s32)b);
    return 2;
}

s32 func_80c46d94(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    Vec3 pos;
    EffEntry *eff;
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    mapObjGetPos(name, &pos);
    eff = func_800af9d8(5);
    func_800afaec(eff, pos.x, pos.y, pos.z, 25.0f, 25.0f, 10.0f);
    effSetName(eff, "heart_app_kira");
    return 2;
}

void func_80c46e14(s32 arg0, u32 *arg1) {
    MarioWork *mw = marioGetPtr();
    switch (arg0) {
    case 0:
    case 1:
        if ((*(u32 *)mw & 0x20000) || func_80171e10() == 3 || func_80171e10() == 4) {
            void *hit = *(void **)((u8 *)mw + 0x1d8);
            if (hit != NULL) {
                if (strncmp(hitGetName(hit), "A2_tou_oti", 10) == 0 ||
                    strncmp(hitGetName(*(void **)((u8 *)mw + 0x1d8)), "A3_tou_oti", 10) == 0) {
                    if (mw->position.y < 1500.0f) {
                        func_80171eac(1);
                        *arg1 |= 0x400;
                    }
                }
            }
        }
        break;
    }
}

s32 func_80c46f04(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_800b6738();
    return 2;
}

s32 func_80c46f28(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    f32 a = evtGetFloat(evt, args[0]);
    f32 b = evtGetFloat(evt, args[1]);
    f32 c = evtGetFloat(evt, args[2]);
    f32 d = evtGetFloat(evt, args[3]);
    func_800b6864(a, b, c, d);
    return 2;
}

s32 func_80c46fc4(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u8 *npc = (u8 *)npcNameToPtr_NoAssert(name);
    if (npc != NULL) {
        s32 id = *(s32 *)(npc + 0x44);
        if (id != -1) {
            animPoseSetFlagF0On(id, 0x20000000);
        }
        *(u32 *)(npc + 0x8) &= ~0x40000000;
        *(u32 *)(npc + 0xc) |= 0x01000000;
    }
    return 2;
}

s32 func_80c47034(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    const char *name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    u8 *mobj = (u8 *)mobjNameToPtrNoAssert(name);
    if (mobj != NULL) {
        s32 id = *(s32 *)(mobj + 0x48);
        if (id != -1) {
            animPoseSetFlagF0On(id, 0x20000000);
        }
        *(u32 *)(mobj + 0x4) |= 0x2000;
    }
    return 2;
}

s32 func_80c47098(EvtEntry *evt, bool isFirstCall) {
    const char *ofsName = "ofs_evt";
    const char *frmName = "frm_evt";
    if (isFirstCall) {
        (*(s32 *)((u8 *)evt + 0x74)) = 0;
    }
    switch ((*(s32 *)((u8 *)evt + 0x74))) {
    case 0: {
        s32 x, y, w, h;
        void *ofs;
        func_80153978(*(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &x, &y, &w, &h, 1);
        offscreenEntry(ofsName);
        func_800354d8(ofsName, 1);
        func_80068358(frmName, "OFF_rot", "A_1", (f32)x, (f32)y, (f32)w, (f32)h);
        func_800691c0(frmName, ofsName);
        func_80069284(frmName, (void *)func_80154bf4);
        ofs = func_800352cc(ofsName);
        *(s32 *)((u8 *)ofs + 0x40) = 6;
        *(s32 *)((u8 *)ofs + 0x44) = 6;
        (*(s32 *)((u8 *)evt + 0x74))++;
        break;
    }
    case 1:
        if (func_8006958c(frmName) != 0) {
            func_80069334(frmName, "A_5");
            (*(s32 *)((u8 *)evt + 0x74))++;
        }
        break;
    case 2:
        if (func_8006958c(frmName) != 0) {
            s32 i, num;
            func_80069420(frmName);
            func_80069334(frmName, "A_2");
            *(u32 *)((u8 *)marioGetPtr() + 0x8) &= ~1;
            *((u8 *)guideGetWork() + 2) &= ~1;
            { s32 extra = fairyGetNumExtra(); s32 base = fairyGetNum(); num = base + extra; }
            for (i = 0; i < num; i++) {
                u16 *f = (u16 *)fairyIdToPtr(i);
                if (f != NULL) {
                    f[0] &= ~2;
                }
            }
            (*(s32 *)((u8 *)evt + 0x74))++;
        }
        break;
    case 3:
        if (func_8006958c(frmName) != 0) {
            func_800698ac(frmName);
            func_800353c4(ofsName);
            return 2;
        }
        break;
    }
    return 0;
}

s32 func_80c47310(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtVar *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    f32 t = evtGetFloat(evt, args[3]);
    x *= t;
    y *= t;
    z *= t;
    { f32 s = (f32)sin(0.017453292f * (180.0f * t)); y += 20.0f * s; }
    evtSetFloat(evt, args[4], x);
    evtSetFloat(evt, args[5], y);
    evtSetFloat(evt, args[6], z);
    return 2;
}

s32 func_80c4741c(EvtEntry *evt, bool isFirstCall) {
    const char *name = "pureheartget";
    EffEntry *eff;
    if (isFirstCall) {
        eff = func_800acc54(0);
        effSetName(eff, name);
        spsndSFXOn("SFX_EVT_PUREHEART_GET_MOJI1");
        (*(s32 *)((u8 *)evt + 0x74)) = 0;
    }
    eff = effNameToPtr(name);
    switch ((*(s32 *)((u8 *)evt + 0x74))) {
    case 0:
        if (func_800accd4(eff) != 0) {
            (*(s32 *)((u8 *)evt + 0x74))++;
        }
        break;
    case 1:
        if (eff == NULL) {
            return 2;
        }
        break;
    }
    return 0;
}

const char *func_80c474dc(const char *name) {
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}

const char *func_80c47530(const char *name) {
    if (*(s8 *)((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) return "T_9C";
        if (strcmp(name, "T_1") == 0) return "T_9B";
    }
    return name;
}

const char *func_80c475b4(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "T_9C";
        if (strcmp(name, "T_1") == 0) return "T_9B";
    } else if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1F";
        if (strcmp(name, "T_1") == 0) return "T_1G";
    }
    return name;
}

const char *func_80c47684(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1C";
        if (strcmp(name, "T_1") == 0) return "T_1B";
    } else if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
        if (strcmp(name, "T_1") == 0) return "T_1B";
    }
    return name;
}

const char *func_80c47754(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
    } else if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1C";
        if (strcmp(name, "T_1") == 0) return "T_1C";
    }
    return name;
}

const char *func_80c47808(const char *name) {
    if (*(s8 *)((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
    }
    return name;
}


static inline void GXPos3f(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xcc008000 = x;
    *(volatile f32 *)0xcc008000 = y;
    *(volatile f32 *)0xcc008000 = z;
}
static inline void GXClr4u8(u8 r, u8 g, u8 b, u8 a) {
    *(volatile u8 *)0xcc008000 = r;
    *(volatile u8 *)0xcc008000 = g;
    *(volatile u8 *)0xcc008000 = b;
    *(volatile u8 *)0xcc008000 = a;
}

void func_80c47870(s32 camId, void *param) {
    Mac02Beam *beam = (Mac02Beam *)param;
    CamEntry *cam = camGetPtr(camId);
    if (lbl_80f64340 != NULL) {
        Mtx34 trans, scale, rot;
        GXSetCullMode(0);
        {
            GXColor fogCol = {0xff, 0xff, 0xff, 0xff};
            GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
        }
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        {
            GXColor matCol = {0x00, 0x00, 0x00, 0xff};
            GXSetChanMatColor(4, &matCol);
        }
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetTevSwapMode(0, 0, 0);
        GXSetNumTexGens(0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);

        PSMTXTrans(trans, beam->pos.x, beam->pos.y, beam->pos.z);
        PSMTXScale(scale, beam->scale * beam->w, beam->scale * beam->h, 1.0f);
        PSMTXRotRad(rot, 'y', 0.017453292f * -(*(f32 *)((u8 *)camGetPtr(camId) + 0x180)));
        PSMTXConcat(rot, scale, scale);
        PSMTXConcat(trans, scale, trans);
        PSMTXConcat(*(Mtx34 *)((u8 *)cam + 0x54), trans, trans);
        GXLoadPosMtxImm(trans, 0);
        GXSetCurrentMtx(0);
        GXSetLineWidth(16, 0);
        GXBegin(0xb0, 0, 5);
        GXPos3f(-0.5f, 0.0f, 0.0f);
        GXPos3f(-0.5f, 1.0f, 0.0f);
        GXPos3f(0.5f, 1.0f, 0.0f);
        GXPos3f(0.5f, 0.0f, 0.0f);
        GXPos3f(-0.5f, 0.0f, 0.0f);
        
    }
}

void func_80c47b18(s32 camId, void *param) {
    Mac02Beam *beam = (Mac02Beam *)param;
    CamEntry *cam = camGetPtr(camId);
    if (lbl_80f64340 != NULL) {
        Mtx34 trans, scale, rot;
        u8 a0, a1, a2;
        GXSetCullMode(0);
        {
            GXColor fogCol = {0xff, 0xff, 0xff, 0xff};
            GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
        }
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetTevSwapMode(0, 0, 0);
        GXSetNumTexGens(0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(11, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 11, 1, 5, 0);

        PSMTXTrans(trans, beam->pos.x, beam->pos.y, beam->pos.z);
        PSMTXScale(scale, beam->scale * beam->w, beam->scale * beam->h, 1.0f);
        PSMTXRotRad(rot, 'y', 0.017453292f * -(*(f32 *)((u8 *)camGetPtr(camId) + 0x180)));
        PSMTXConcat(rot, scale, scale);
        PSMTXConcat(trans, scale, trans);
        PSMTXConcat(*(Mtx34 *)((u8 *)cam + 0x54), trans, trans);
        GXLoadPosMtxImm(trans, 0);
        GXSetCurrentMtx(0);

        a0 = (u8)((s32)(100.0f * (f32)sin((3.141592f * (f32)(*(u32 *)((u8 *)gp + 0x14) * 4)) / 180.0f)) + 100);
        a1 = (u8)((s32)(100.0f * (f32)sin((3.141592f * (f32)(*(u32 *)((u8 *)gp + 0x14) * 5)) / 180.0f)) + 100);
        a2 = (u8)((s32)(100.0f * (f32)sin((3.141592f * (f32)(*(u32 *)((u8 *)gp + 0x14) * 6)) / 180.0f)) + 100);

        GXBegin(0x80, 0, 4);
        GXPos3f(-0.5f, 0.0f, -1.0f);
        GXClr4u8(240, 240, 100, a0);
        GXPos3f(-0.5f, 1.0f, -1.0f);
        GXClr4u8(255, 255, 255, a1);
        GXPos3f(0.5f, 1.0f, -1.0f);
        GXClr4u8(255, 255, 255, a2);
        GXPos3f(0.5f, 0.0f, -1.0f);
        GXClr4u8(255, 255, 255, a1);
        
    }
}

s32 func_80c47ecc(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    lbl_80f64340 = (Mac02Beam *)__memAlloc(1, 0x54);
    memset(lbl_80f64340, 0, 0x54);
    return 2;
}

s32 func_80c47f0c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    if (lbl_80f64340 != NULL) {
        __memFree(1, lbl_80f64340);
    }
    lbl_80f64340 = NULL;
    return 2;
}

s32 func_80c47f50(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    MarioWork *mw = marioGetPtr();
    Mac02Beam *beam;
    if (lbl_80f64340 == NULL) {
        return 2;
    }
    beam = &lbl_80f64340[idx];
    switch (idx) {
    case 0:
        if (*(s8 *)((u8 *)mw + 0x38) == 0) {
            beam->pos = mw->position;
        } else {
            NPCEntry *npc = npcNameToPtr("mario_n");
            beam->pos = npc->position;
        }
        beam->w = 100.0f;
        beam->h = 100.0f;
        break;
    case 1:
        if (*(s8 *)((u8 *)mw + 0x38) == 1) {
            beam->pos = mw->position;
        } else {
            NPCEntry *npc = npcNameToPtr("peach");
            beam->pos = npc->position;
        }
        beam->w = 100.0f;
        beam->h = 100.0f;
        break;
    case 2:
        if (*(s8 *)((u8 *)mw + 0x38) == 2) {
            beam->pos = mw->position;
        } else {
            NPCEntry *npc = npcNameToPtr("koopa");
            beam->pos = npc->position;
        }
        beam->w = 100.0f;
        beam->h = 100.0f;
        break;
    }
    beam->pos.x = -370.0f;
    beam->scale = 0.0f;
    beam->flags = 1;
    spsndSFXOn_3D("SFX_BS_DMN_FLAME_EXTEND1", &beam->pos);
    return 2;
}

s32 func_80c48134(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    if (lbl_80f64340 == NULL) {
        return 2;
    }
    return (lbl_80f64340[idx].flags & 2) ? 2 : 0;
}

s32 func_80c48188(EvtEntry *evt, bool isFirstCall) {
    s32 idx = evtGetValue(evt, evt->pCurData[0]);
    Mac02Beam *beam;
    if (lbl_80f64340 == NULL) {
        return 2;
    }
    beam = &lbl_80f64340[idx];
    if (isFirstCall) {
        (*(s32 *)((u8 *)evt + 0x74)) = 0;
    }
    switch ((*(s32 *)((u8 *)evt + 0x74))) {
    case 0:
        *(u64 *)((u8 *)evt + 0x190) = *(u64 *)((u8 *)evt + 0x0);
        (*(s32 *)((u8 *)evt + 0x74))++;
        break;
    case 1: {
        s32 ms = (s32)OSTicksToMilliseconds((s32)(*(u32 *)((u8 *)evt + 0x4) - *(u32 *)((u8 *)evt + 0x194)));
        if (ms < 1000) {
            beam->scale = intplGetValue(11, 0.0f, 1.0f, ms, 1000);
        } else {
            beam->scale = 1.0f;
            beam->flags |= 2;
            (*(s32 *)((u8 *)evt + 0x74))++;
        }
        break;
    }
    case 2:
        break;
    }
    dispEntry(5, 4, dispCalcZ(&beam->pos), func_80c47870, beam);
    if (beam->flags & 2) {
        dispEntry(5, 10, dispCalcZ(&beam->pos), func_80c47b18, beam);
    }
    return 0;
}

const char *func_80c4830c(const char *name) {
    if (*(s8 *)((u8 *)marioGetPtr() + 0x38) == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1F";
        if (strcmp(name, "T_1") == 0) return "T_1G";
    }
    return name;
}

const char *func_80c48390(const char *name) {
    if (*(s8 *)((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
    }
    return name;
}

const char *func_80c483f8(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
    }
    if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1H";
        if (strcmp(name, "T_1") == 0) return "T_1J";
    }
    return name;
}

const char *func_80c484b4(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "T_9C";
        if (strcmp(name, "T_1") == 0) return "T_9B";
    } else if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1C";
        if (strcmp(name, "T_1") == 0) return "T_1C";
    }
    return name;
}

const char *func_80c48584(const char *name) {
    s8 id = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (id == 1) {
        if (strcmp(name, "S_1") == 0) return "T_9C";
        if (strcmp(name, "T_1") == 0) return "T_9B";
    } else if (id == 2) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
        if (strcmp(name, "T_1") == 0) return "T_1B";
    }
    return name;
}

const char *func_80c48654(const char *name) {
    if (*(s8 *)((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) return "S_1B";
    }
    return name;
}

s32 func_80c486bc(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *npc = (u8 *)npcNameToPtr("yogensyo");
    *(u32 *)(npc + 0x8) &= ~0x40000000;
    return 2;
}

s32 func_80c486f8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 *npc = (u8 *)npcNameToPtr("yogensyo");
    *(u32 *)(npc + 0x8) |= 0x40000000;
    return 2;
}

void func_80c48734(void) {
    MarioWork *mw = marioGetPtr();
    f32 z = mw->position.z;
    if (z >= 300.0f) {
        f32 nz = 250.0f;
        mw->position.z = nz;
        *(f32 *)((u8 *)mw + 0xe8) = nz;
        *(f32 *)((u8 *)mw + 0xf4) = nz;
    } else {
        s32 idx = *(s32 *)((u8 *)mw + 0x1550);
        f32 *arr = *(f32 **)((u8 *)mw + 0x1554);
        f32 z0 = ((f32 (*)[2])arr)[idx][0];
        f32 z1 = arr[idx * 2 + 1];
        f32 nz;
        if (fabs(z - z0) < fabs(z - z1)) {
            nz = z0 + 30.0f;
        } else {
            nz = z1 - 30.0f;
        }
        mw->position.z = nz;
        *(f32 *)((u8 *)mw + 0xe8) = nz;
        *(f32 *)((u8 *)mw + 0xf4) = nz;
    }
}

#ifdef __cplusplus
}
#endif
