#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>
#include <msl/string.h>

#pragma warn_unusedarg off
#pragma warn_implicitconv off

#ifdef __cplusplus
extern "C" {
#endif

typedef struct An409Actor {
    s32 state;
    Vec3 pos;
    Vec3 basePos;
    f32 speed;
    f32 angle;
    f32 gravity;
    f32 velY;
    s32 timer;
    s32 groupIdx;
    s32 unk34;
    u64 startTime;
} An409Actor;

typedef struct An409Group {
    char modelName[16];
    char animName[16];
    f32 duration;
    s32 startIdx;
    s32 frameCount;
} An409Group;

typedef struct An409PoseDef {
    const char *modelName;
    const char *animName;
    f32 frame;
} An409PoseDef;

typedef struct An409Work {
    s32 count;
    An409Actor *actors;
    s32 state;
    s32 timer;
    Vec3 pos0;
    Vec3 pos1;
    An409Group groups[32];
    s32 groupCount;
    An409PoseDef *poseDefs;
} An409Work;

typedef struct ExtPose {
    u32 flags;
    f32 rotY;
    u32 unk08;
    Mtx34 *mtx;
    s32 poseIdx;
    u8 unk14[0xc];
} ExtPose;

extern An409Work *lbl_80f657c0;
extern const char lbl_80ce3964[];
extern const f32 lbl_80ce39d8[];

extern s32 rand(void);
extern f64 sin(f64);
extern f64 cos(f64);
extern ExtPose *extGetPosePtr(void);
extern void extLoadRenderMode(void);
extern void extLoadVertex(void);
extern void extLoadTexture(void);
extern void extLoadTev(void);
extern void extDraw(void);
extern void extLoadTextureExit(void);

#define F_0      lbl_80ce39d8[0]
#define F_400    lbl_80ce39d8[1]
#define F_600    lbl_80ce39d8[2]
#define F_125    lbl_80ce39d8[3]
#define F_100    lbl_80ce39d8[4]
#define F_300    lbl_80ce39d8[5]
#define F_M300   lbl_80ce39d8[6]
#define F_90     lbl_80ce39d8[7]
#define F_270    lbl_80ce39d8[8]
#define F_50     lbl_80ce39d8[9]
#define F_M30    lbl_80ce39d8[10]
#define F_M200   lbl_80ce39d8[11]
#define F_M50    lbl_80ce39d8[12]
#define F_200    lbl_80ce39d8[13]
#define F_M275   lbl_80ce39d8[14]
#define F_M525   lbl_80ce39d8[15]
#define F_2      lbl_80ce39d8[16]
#define F_1      lbl_80ce39d8[17]
#define F_DEG2RAD lbl_80ce39d8[18]
#define F_M1     lbl_80ce39d8[19]
#define F_05     lbl_80ce39d8[20]
#define F_M800   lbl_80ce39d8[21]
#define F_01     lbl_80ce39d8[22]
#define F_0008   lbl_80ce39d8[23]
#define F_60     lbl_80ce39d8[24]
#define F_1000   lbl_80ce39d8[25]

#define S_BASE lbl_80ce3964

void func_80c75088(void);
void func_80c751e4(An409Actor *actor, const char *modelName, const char *animName);
s32 func_80c752d8(EvtEntry *entry, bool firstRun);
void func_80c75a74(void);
void func_80c75ca0(void);
void func_80c76490(s32 camId, void *param);
void func_80c764c4(void);
s32 func_80c764e4(EvtEntry *entry, bool firstRun);
s32 func_80c76528(EvtEntry *entry, bool firstRun);
const char *func_80c765d4(const char *name);
const char *func_80c7663c(void *unused, const char *name);

void func_80c75088(void) {
    char prevModel[32];
    char prevAnim[32];
    An409PoseDef *def;
    s32 idx;
    s32 startIdx;

    idx = 0;
    def = lbl_80f657c0->poseDefs;
    strcpy(prevModel, S_BASE);
    strcpy(prevAnim, S_BASE);
    lbl_80f657c0->groupCount = -1;

    do {
        const char *m = def->modelName;
        if (strcmp(m, prevModel) != 0 || strcmp(def->animName, prevAnim) != 0) {
            strcpy(prevModel, m);
            strcpy(prevAnim, def->animName);
            startIdx = idx;
            lbl_80f657c0->groupCount++;
        }
        strcpy(lbl_80f657c0->groups[lbl_80f657c0->groupCount].modelName, prevModel);
        strcpy(lbl_80f657c0->groups[lbl_80f657c0->groupCount].animName, prevAnim);
        lbl_80f657c0->groups[lbl_80f657c0->groupCount].startIdx = startIdx;
        lbl_80f657c0->groups[lbl_80f657c0->groupCount].frameCount = (idx - startIdx) + 1;
        lbl_80f657c0->groups[lbl_80f657c0->groupCount].duration = def->frame;
        idx++;
        def++;
    } while (def->modelName != NULL);

    lbl_80f657c0->groupCount++;
}

#pragma dont_inline on
void func_80c751e4(An409Actor *actor, const char *modelName, const char *animName) {
    An409Group *grp = lbl_80f657c0->groups;
    s32 i;

    for (i = 0; i < lbl_80f657c0->groupCount; i++, grp++) {
        if (strcmp(grp->modelName, modelName) == 0 && strcmp(grp->animName, animName) == 0) {
            break;
        }
    }

    if (i >= lbl_80f657c0->groupCount) {
        __assert2(S_BASE + 0x01, 0xc1, S_BASE + 0x0a, S_BASE + 0x0c, modelName, animName);
        return;
    }

    if (actor->groupIdx != i) {
        actor->groupIdx = (s16)i;
        actor->startTime = (u64)(*(s64 *)((u8 *)gp + 0xf8) + (s64)rand());
    }
}
#pragma dont_inline reset

s32 func_80c752d8(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    s32 num = 0;
    s32 i;

    lbl_80f657c0 = (An409Work *)__memAlloc(1, sizeof(An409Work));
    memset(lbl_80f657c0, 0, sizeof(An409Work));
    lbl_80f657c0->count = 1000;
    lbl_80f657c0->actors = (An409Actor *)__memAlloc(1, lbl_80f657c0->count * sizeof(An409Actor));
    memset(lbl_80f657c0->actors, 0, lbl_80f657c0->count * sizeof(An409Actor));
    lbl_80f657c0->poseDefs = (An409PoseDef *)__memAlloc(1, 0x600);
    memset(lbl_80f657c0->poseDefs, 0, 0x600);

    for (i = 0; i < 20; i++) {
        lbl_80f657c0->poseDefs[num].modelName = S_BASE + 0x28;
        lbl_80f657c0->poseDefs[num].animName = S_BASE + 0x32;
        lbl_80f657c0->poseDefs[num].frame = (f32)i;
        num++;
    }
    for (i = 0; i < 16; i++) {
        lbl_80f657c0->poseDefs[num].modelName = S_BASE + 0x28;
        lbl_80f657c0->poseDefs[num].animName = S_BASE + 0x36;
        lbl_80f657c0->poseDefs[num].frame = (f32)i;
        num++;
    }
    for (i = 0; i < 32; i++) {
        lbl_80f657c0->poseDefs[num].modelName = S_BASE + 0x3a;
        lbl_80f657c0->poseDefs[num].animName = S_BASE + 0x36;
        lbl_80f657c0->poseDefs[num].frame = (f32)i;
        num++;
    }

    lbl_80f657c0->poseDefs[num].modelName = NULL;
    if (num >= 0x80) {
        __assert2(S_BASE + 0x01, 0xf4, S_BASE + 0x45, S_BASE + 0x4f);
    }

    evtSetValue(entry, args[0], (s32)lbl_80f657c0->poseDefs);
    return EVT_RET_CONTINUE;
}

void func_80c75a74(void) {
    An409Actor *actor;
    ExtPose *pose = extGetPosePtr();
    actor = lbl_80f657c0->actors;
    s32 i;

    func_80c75088();

    for (i = 0; i < lbl_80f657c0->count; i++, pose++, actor++) {
        f32 x = (F_400 + frand(F_600)) - F_125;
        f32 y = F_100 + frand(F_300);
        f32 z = F_M300 + frand(F_600);

        if ((i & 1) == 0) {
            actor->pos.x = x;
            actor->pos.y = y;
            actor->pos.z = z;
            pose->rotY = F_90;
            func_80c751e4(actor, S_BASE + 0x3a, S_BASE + 0x36);
        } else {
            actor->pos.x = -x;
            actor->pos.y = y;
            actor->pos.z = z;
            pose->rotY = F_270;
            func_80c751e4(actor, S_BASE + 0x28, S_BASE + 0x36);
        }

        pose->flags |= 6;
        PSMTXIdentity(*pose->mtx);
        (*pose->mtx)[0][3] = actor->pos.x;
        (*pose->mtx)[1][3] = actor->pos.y;
        (*pose->mtx)[2][3] = actor->pos.z;
        pose->poseIdx = 0;
        actor->state = 0;
    }

    lbl_80f657c0->state = 0;
    lbl_80f657c0->timer = 0;
    {
        Vec3 v = { 0.0f, 0.0f, 0.0f };
        lbl_80f657c0->pos0 = v;
    }
    {
        Vec3 v = { 0.0f, 0.0f, 0.0f };
        lbl_80f657c0->pos1 = v;
    }
}

void func_80c75ca0(void) {
    s32 i;
    ExtPose *pose;
    An409Actor *actor;

    switch (lbl_80f657c0->state) {
        case 0:
            break;
        case 1:
            if (lbl_80f657c0->timer < 120) {
                lbl_80f657c0->timer++;
                lbl_80f657c0->pos0.x = intplGetValue(0, F_300, F_50, lbl_80f657c0->timer, 120);
                lbl_80f657c0->pos0.y = F_M30;
            }
            break;
        case 2:
            if (lbl_80f657c0->timer < 60) {
                lbl_80f657c0->timer++;
                lbl_80f657c0->pos0.x = intplGetValue(0, F_50, F_M200, lbl_80f657c0->timer, 60);
                lbl_80f657c0->pos0.y = F_M30;
            }
            break;
        case 3:
            if (lbl_80f657c0->timer < 120) {
                lbl_80f657c0->timer++;
                lbl_80f657c0->pos1.x = intplGetValue(0, F_M300, F_M50, lbl_80f657c0->timer, 120);
                lbl_80f657c0->pos1.y = F_M30;
            }
            break;
        case 4:
            if (lbl_80f657c0->timer < 60) {
                lbl_80f657c0->timer++;
                lbl_80f657c0->pos1.x = intplGetValue(0, F_M50, F_200, lbl_80f657c0->timer, 60);
                lbl_80f657c0->pos1.y = F_M30;
            }
            break;
        case 5:
            if (lbl_80f657c0->timer < 30) {
                lbl_80f657c0->timer++;
                lbl_80f657c0->pos0.x = intplGetValue(0, F_M200, F_M275, lbl_80f657c0->timer, 30);
                lbl_80f657c0->pos0.y = F_M30;
                lbl_80f657c0->pos1.x = -lbl_80f657c0->pos0.x;
                lbl_80f657c0->pos1.y = lbl_80f657c0->pos0.y;
            }
            break;
        case 6:
            lbl_80f657c0->pos0.x = F_M525;
            lbl_80f657c0->pos0.y = F_0;
            lbl_80f657c0->pos1.x = -lbl_80f657c0->pos0.x;
            lbl_80f657c0->pos1.y = F_0;
            break;
    }

    pose = extGetPosePtr();
    actor = lbl_80f657c0->actors;
    for (i = 0; i < lbl_80f657c0->count; i++, actor++, pose++) {
        if (lbl_80f657c0->state == 6) {
            switch (actor->state) {
                case 0:
                    if (i & 1) {
                        func_80c751e4(actor, S_BASE + 0x28, S_BASE + 0x32);
                    }
                    actor->angle = -pose->rotY;
                    actor->speed = F_2 + frand(F_1);
                    actor->timer = irand(10) + 20;
                    actor->basePos.x = actor->pos.x;
                    actor->basePos.y = actor->pos.y;
                    actor->basePos.z = actor->pos.z;
                    actor->state++;
                    break;
                case 1:
                    actor->pos.x += actor->speed * (f32)sin(F_DEG2RAD * actor->angle);
                    actor->pos.z += actor->speed * -(f32)cos(F_DEG2RAD * actor->angle);
                    actor->timer--;
                    if (actor->timer < 0) {
                        if (rand() % 1000 > 10) {
                            f32 dist = distABf(actor->basePos.x, actor->basePos.z, actor->pos.x, actor->pos.z);
                            actor->angle *= F_M1;
                            actor->speed = F_2 + frand(F_1);
                            actor->timer = (s32)(dist / actor->speed);
                            if (actor->timer < 1) {
                                actor->timer = 1;
                            }
                            actor->gravity = F_1 + frand(F_1);
                            actor->velY = (F_0 / (f32)actor->timer) + F_05 * (actor->gravity * (f32)actor->timer);
                            actor->state++;
                        } else {
                            f32 dist = F_2 * distABf(actor->basePos.x, actor->basePos.z, actor->pos.x, actor->pos.z);
                            actor->angle *= F_M1;
                            actor->speed = F_01 + frand(F_01);
                            actor->timer = (s32)(dist / actor->speed);
                            if (actor->timer < 1) {
                                actor->timer = 1;
                            }
                            actor->gravity = F_0008 + frand(F_0);
                            actor->velY = (F_M800 / (f32)actor->timer) + F_05 * (actor->gravity * (f32)actor->timer);
                            actor->state++;
                            (*pose->mtx)[1][1] = F_M1;
                        }
                    }
                    break;
                case 2:
                    actor->pos.x += actor->speed * (f32)sin(F_DEG2RAD * actor->angle);
                    actor->pos.z += actor->speed * -(f32)cos(F_DEG2RAD * actor->angle);
                    actor->pos.y += actor->velY;
                    actor->velY -= actor->gravity;
                    actor->timer--;
                    if (actor->timer < 0) {
                        actor->pos.x = actor->basePos.x;
                        actor->pos.y = actor->basePos.y;
                        actor->pos.z = actor->basePos.z;
                        actor->state = 0;
                        (*pose->mtx)[1][1] = F_1;
                    }
                    break;
            }
        }
        (*pose->mtx)[0][3] = actor->pos.x + ((i & 1) ? lbl_80f657c0->pos1.x : lbl_80f657c0->pos0.x);
        (*pose->mtx)[1][3] = actor->pos.y + ((i & 1) ? lbl_80f657c0->pos1.y : lbl_80f657c0->pos0.y);
        (*pose->mtx)[2][3] = actor->pos.z;
    }

    {
        s32 j;
        pose = extGetPosePtr();
        for (j = 0; j < lbl_80f657c0->count; j++, pose++) {
            An409Actor *a = &lbl_80f657c0->actors[j];
        An409Group *grp = &lbl_80f657c0->groups[a->groupIdx];
        u64 now = *(u64 *)((u8 *)gp + 0xf8);
        u64 diff = now - a->startTime;
        f32 t = ((F_60 * (f32)(diff / ((*(u32 *)0x800000f8 >> 2) / 1000))) / F_1000) / grp->duration;
        if (t >= F_1) {
            a->startTime = now;
            t = F_0;
        }
            pose->poseIdx = grp->startIdx + (s32)((f32)(grp->frameCount - 1) * t);
        }
    }
}

void func_80c76490(s32 camId, void *param) {
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();
}

void func_80c764c4(void) {
    dispEntry(5, 7, F_0, func_80c76490, NULL);
}

s32 func_80c764e4(EvtEntry *entry, bool firstRun) {
    lbl_80f657c0->state = evtGetValue(entry, entry->pCurData[0]);
    lbl_80f657c0->timer = 0;
    return EVT_RET_CONTINUE;
}

s32 func_80c76528(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    s32 side = evtGetValue(entry, args[0]);
    s32 show = evtGetValue(entry, args[1]);
    ExtPose *pose = extGetPosePtr();
    s32 i;

    for (i = 0; i < lbl_80f657c0->count; i++, pose++) {
        if ((i & 1) == side) {
            if (show != 0) {
                pose->flags |= 1;
            } else {
                pose->flags &= ~1;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

const char *func_80c765d4(const char *name) {
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, S_BASE + 0x59) == 0) {
            return S_BASE + 0x5d;
        }
    }
    return name;
}

const char *func_80c7663c(void *unused, const char *name) {
    if (strcmp(name, S_BASE + 0x59) == 0) {
        return S_BASE + 0x62;
    }
    if (strcmp(name, S_BASE + 0x6b) != 0) {
        return name;
    }
    return S_BASE + 0x67;
}

#ifdef __cplusplus
}
#endif
