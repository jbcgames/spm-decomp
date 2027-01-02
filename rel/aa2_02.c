#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/bgdrv.h>
#include <spm/mapdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <wii/os.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Aa2_02ModelDef {
    const char * modelName;
    const char * animName;
    f32 time;
} Aa2_02ModelDef;

typedef struct Aa2_02AnimGroup {
    char modelName[16];
    char animName[16];
    f32 time;
    s32 startIdx;
    s32 count;
} Aa2_02AnimGroup;

typedef struct Aa2_02Entry {
    s32 state;
    u32 unk_04;
    Vec3 pos;
    Vec3 targetPos;
    f32 baseY;
    u8 pad_24[0x0C];
    f32 speed;
    f32 angle;
    f32 gravity;
    s16 jumpTimer;
    u16 pad_3E;
    f32 velY;
    s32 groupIdx;
    s64 animStartTime;
    s32 waitTimer;
    f32 rotZ;
    f32 rotSpeed;
    u32 pad_5C;
} Aa2_02Entry;

typedef struct Aa2_02Work {
    s32 count;
    Aa2_02Entry * entries;
    Aa2_02AnimGroup groups[32];
    s32 groupCount;
    Aa2_02ModelDef * defs;
    u8 flag;
} Aa2_02Work;

typedef struct ExtPose {
    u32 flags;
    f32 rotY;
    u32 unk_08;
    Mtx34 * mtx;
    s32 poseIdx;
    u8 pad_14[0x0C];
} ExtPose;

extern Aa2_02Work * lbl_80f65878;

extern s32 rand(void);
extern ExtPose * extGetPosePtr(void);
extern void extLoadRenderMode(void);
extern void extLoadVertex(void);
extern void extLoadTexture(void);
extern void extLoadTev(void);
extern void extDraw(void);
extern void extLoadTextureExit(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void func_800bd97c(s32, f32, f32, f32);
extern EffEntry * func_8009ad28(s32, f32, f32, f32);
extern EffEntry * func_8009c2b4(s32, f32, f32, f32);
extern void * func_800ba430(s32);
extern void func_800ba550(void *, s32, const char *);
extern void func_80153978(s32, s32, s32 *, s32 *, s32 *, s32 *, s32);
extern void * guideGetWork(void);
extern void marioGetScreenPos(Vec3 * pos, f32 * x, f32 * y, f32 * z);
extern void func_80154694(s32, s32, s32, s32 *, s32 *, s32 *, s32 *);

void func_80c7ec18(void);
s32 func_80c7ed74(EvtEntry * entry, bool isFirstCall);
void func_80c7f9b4(void);
void func_80c7fbac(void);
void func_80c800b8(s32 camId, void * param);
void func_80c800ec(void);
s32 func_80c8010c(EvtEntry * entry, bool isFirstCall);
s32 func_80c80154(EvtEntry * entry, bool isFirstCall);
s32 func_80c80280(EvtEntry * entry, bool isFirstCall);
s32 func_80c803c0(EvtEntry * entry, bool isFirstCall);
s32 func_80c8050c(EvtEntry * entry, bool isFirstCall);
s32 func_80c80590(EvtEntry * entry, bool isFirstCall);
s32 func_80c8064c(EvtEntry * entry, bool isFirstCall);
s32 func_80c80708(EvtEntry * entry, bool isFirstCall);
void func_80c80744(const char * param, s32 flag);
s32 func_80c80790(EvtEntry * entry, bool isFirstCall);

void func_80c7ec18(void)
{
    Aa2_02ModelDef * def;
    char modelBuf[32];
    char animBuf[32];
    s32 i;
    s32 startIdx;

    i = 0;
    def = lbl_80f65878->defs;
    strcpy(modelBuf, "");
    strcpy(animBuf, "");
    lbl_80f65878->groupCount = -1;
    do
    {
        if (strcmp(def->modelName, modelBuf) != 0 || strcmp(def->animName, animBuf) != 0)
        {
            strcpy(modelBuf, def->modelName);
            strcpy(animBuf, def->animName);
            startIdx = i;
            lbl_80f65878->groupCount++;
        }
        strcpy(lbl_80f65878->groups[lbl_80f65878->groupCount].modelName, modelBuf);
        strcpy(lbl_80f65878->groups[lbl_80f65878->groupCount].animName, animBuf);
        lbl_80f65878->groups[lbl_80f65878->groupCount].startIdx = startIdx;
        lbl_80f65878->groups[lbl_80f65878->groupCount].count = i - startIdx + 1;
        lbl_80f65878->groups[lbl_80f65878->groupCount].time = def->time;
        i++;
        def++;
    } while (def->modelName != NULL);
    lbl_80f65878->groupCount++;
}

s32 func_80c7ed74(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 num;
    s32 i;

    lbl_80f65878 = (Aa2_02Work *)__memAlloc(HEAP_MAP, sizeof(Aa2_02Work));
    memset(lbl_80f65878, 0, sizeof(Aa2_02Work));
    lbl_80f65878->count = 100;
    lbl_80f65878->entries = (Aa2_02Entry *)__memAlloc(HEAP_MAP, lbl_80f65878->count * sizeof(Aa2_02Entry));
    memset(lbl_80f65878->entries, 0, lbl_80f65878->count * sizeof(Aa2_02Entry));
    lbl_80f65878->defs = (Aa2_02ModelDef *)__memAlloc(HEAP_MAP, 128 * sizeof(Aa2_02ModelDef));
    memset(lbl_80f65878->defs, 0, 128 * sizeof(Aa2_02ModelDef));

    num = 0;
    for (i = 0; i < 7; i++)
    {
        lbl_80f65878->defs[num].modelName = "e_kuribo";
        lbl_80f65878->defs[num].animName = "kuribo_S_1";
        lbl_80f65878->defs[num].time = 2.0f * (2.0f * (f32)i);
        num++;
    }
    for (i = 0; i < 7; i++)
    {
        lbl_80f65878->defs[num].modelName = "e_kuribo";
        lbl_80f65878->defs[num].animName = "toge_kuribo_S_1";
        lbl_80f65878->defs[num].time = 2.0f * (2.0f * (f32)i);
        num++;
    }
    for (i = 0; i < 7; i++)
    {
        lbl_80f65878->defs[num].modelName = "e_kuribo";
        lbl_80f65878->defs[num].animName = "pata_kuribo_S_1";
        lbl_80f65878->defs[num].time = 2.0f * (2.0f * (f32)i);
        num++;
    }
    for (i = 0; i < 6; i++)
    {
        lbl_80f65878->defs[num].modelName = "n_noko_2";
        lbl_80f65878->defs[num].animName = "NKT_S_1";
        lbl_80f65878->defs[num].time = 2.0f * (3.0f * (f32)i);
        num++;
    }
    for (i = 0; i < 5; i++)
    {
        lbl_80f65878->defs[num].modelName = "n_noko_2";
        lbl_80f65878->defs[num].animName = "PTP_S_1";
        lbl_80f65878->defs[num].time = 2.0f * (3.0f * (f32)i);
        num++;
    }
    for (i = 0; i < 13; i++)
    {
        lbl_80f65878->defs[num].modelName = "e_burosu_h";
        lbl_80f65878->defs[num].animName = "BRO_S_1";
        lbl_80f65878->defs[num].time = 3.0f * (f32)i;
        num++;
    }

    lbl_80f65878->defs[num].modelName = "e_kuribo";
    lbl_80f65878->defs[num].animName = "kuribo_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = "e_kuribo";
    lbl_80f65878->defs[num].animName = "toge_kuribo_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = "e_kuribo";
    lbl_80f65878->defs[num].animName = "pata_kuribo_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = "n_noko_2";
    lbl_80f65878->defs[num].animName = "NKT_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = "n_noko_2";
    lbl_80f65878->defs[num].animName = "PTP_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = "e_burosu_h";
    lbl_80f65878->defs[num].animName = "BRO_D_1";
    lbl_80f65878->defs[num].time = 0.0f;
    num++;

    lbl_80f65878->defs[num].modelName = NULL;
    num++;

    if (!(num < 128))
    {
        __assert2("aa2_02.c", 0x1cf, "num < max", "\x82\xa8\x82\xa8\x82\xb7\x82\xac\n");
    }

    evtSetValue(entry, args[0], (s32)lbl_80f65878->defs);
    return EVT_RET_CONTINUE;
}

void func_80c7f9b4(void)
{
    ExtPose * pose = extGetPosePtr();
    Aa2_02Entry * ep = lbl_80f65878->entries;
    s32 i;

    func_80c7ec18();
    for (i = 0; i < lbl_80f65878->count; i++, pose++, ep++)
    {
        ep->pos.x = frand(450.0f);
        ep->pos.y = 0.0f;
        ep->pos.z = -100.0f + frand(200.0f);
        ep->pos.z = 25.0f * (f32)(irand(8) - 4);
        pose->flags |= 7;
        PSMTXIdentity(*pose->mtx);
        (*pose->mtx)[0][3] = ep->pos.x;
        (*pose->mtx)[1][3] = ep->pos.y;
        (*pose->mtx)[2][3] = ep->pos.z;
        pose->rotY = 270.0f;
        pose->poseIdx = 0;
        ep->groupIdx = rand() % (lbl_80f65878->groupCount / 2);
        ep->animStartTime = gp->time + rand();
        if (ep->groupIdx == 2 || ep->groupIdx == 4)
        {
            ep->pos.y = frand(100.0f);
        }
        ep->baseY = ep->pos.y;
    }
    lbl_80f65878->flag = 0;
}

void func_80c7fbac(void)
{
    ExtPose * pose = extGetPosePtr();
    Aa2_02Entry * ep = lbl_80f65878->entries;
    s32 i;
    Vec3 diff;
    Mtx34 transMtx;
    Mtx34 rotMtx;
    Mtx34 workMtx;

    for (i = 0; i < lbl_80f65878->count; i++, pose++, ep++)
    {
        if (pose->flags & 1)
        {
            switch (ep->state)
            {
                case 0:
                case 8:
                    (*pose->mtx)[0][3] = ep->pos.x;
                    (*pose->mtx)[1][3] = ep->pos.y;
                    (*pose->mtx)[2][3] = ep->pos.z;
                    if (lbl_80f65878->flag == 0 && ep->state == 0 && irand(1000) < 10)
                    {
                        ep->jumpTimer = 20;
                        ep->gravity = 0.2f + frand(0.10000001f);
                        ep->velY = ep->gravity * (f32)ep->jumpTimer * 0.5f;
                        ep->state = 5;
                    }
                    break;

                case 1:
                    ep->pos.x += ep->speed * (f32)sin(0.017453292f * ep->angle);
                    ep->pos.z += ep->speed * -(f32)cos(0.017453292f * ep->angle);
                    pose->rotY = 180.0f + ep->angle;
                    if (((f32 (*)(const Vec3 *, const Vec3 *))PSVECDistance)(&ep->pos, &ep->targetPos) < ep->speed)
                    {
                        ep->pos.x = ep->targetPos.x;
                        ep->pos.z = ep->targetPos.z;
                        ep->state = 0;
                        pose->rotY = 180.0f + angleABf(ep->targetPos.x, 0.0f, 250.0f, 0.0f);
                    }
                    (*pose->mtx)[0][3] = ep->pos.x;
                    (*pose->mtx)[1][3] = ep->pos.y;
                    (*pose->mtx)[2][3] = ep->pos.z;
                    break;

                case 5:
                    ep->pos.y += ep->velY;
                    ep->velY -= ep->gravity;
                    if (--ep->jumpTimer < 0)
                    {
                        ep->pos.y = ep->baseY;
                        ep->state = 0;
                    }
                    (*pose->mtx)[0][3] = ep->pos.x;
                    (*pose->mtx)[1][3] = ep->pos.y;
                    (*pose->mtx)[2][3] = ep->pos.z;
                    break;

                case 10:
                    if (ep->waitTimer != 0)
                    {
                        ep->waitTimer--;
                        if (ep->waitTimer == 0)
                        {
                            ep->groupIdx += lbl_80f65878->groupCount / 2;
                        }
                    }
                    else
                    {
                        PSVECSubtract(&ep->targetPos, &ep->pos, &diff);
                        if (PSVecMag(&diff) < ep->speed)
                        {
                            pose->flags &= ~1;
                        }
                        else
                        {
                            PSVECNormalize(&diff, &diff);
                            PSVECScale(&diff, &diff, ep->speed);
                            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&ep->pos, &diff, &ep->pos);
                        }
                        ep->rotZ += ep->rotSpeed;
                        PSMTXTrans(workMtx, 0.0f, 15.0f, 0.0f);
                        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'z', 0.017453292f * ep->rotZ);
                        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(workMtx, rotMtx, workMtx);
                        PSMTXTrans(transMtx, 0.0f, -15.0f, 0.0f);
                        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(workMtx, transMtx, workMtx);
                        PSMTXTrans(transMtx, ep->pos.x, ep->pos.y, ep->pos.z);
                        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, workMtx, *pose->mtx);
                    }
                    break;

                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                case 9:
                    break;
            }
        }
    }

    pose = extGetPosePtr();
    for (i = 0; i < lbl_80f65878->count; i++, pose++)
    {
        Aa2_02Entry * ep2 = &lbl_80f65878->entries[i];
        Aa2_02AnimGroup * grp = &lbl_80f65878->groups[ep2->groupIdx];
        u64 elapsedMs = ((u64)(gp->time - ep2->animStartTime) / (*(u32 *)0x800000F8 / 4 / 1000));
        f32 t = 60.0f * (f32)elapsedMs / 1000.0f / grp->time;
        if (t >= 1.0f)
        {
            ep2->animStartTime = gp->time;
            t = 0.0f;
        }
        pose->poseIdx = grp->startIdx + (s32)((f32)(grp->count - 1) * t);
    }
}

void func_80c800b8(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();
}

void func_80c800ec(void)
{
    dispEntry(5, 7, 0.0f, func_80c800b8, NULL);
}

s32 func_80c8010c(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    Aa2_02Entry * ep = lbl_80f65878->entries;
    s32 i;

    for (i = 0; i < lbl_80f65878->count; i++, ep++)
    {
        ep->pos.y = ep->targetPos.y = ep->baseY;
        ep->state = 8;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c80154(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    Aa2_02Entry * ep = lbl_80f65878->entries;
    s32 i;

    for (i = 0; i < lbl_80f65878->count; i++, ep++)
    {
        if (ep->pos.x > 250.0f)
        {
            ep->targetPos.x = ep->pos.x + 150.0f;
            ep->targetPos.y = ep->pos.y;
            ep->targetPos.z = ep->pos.z;
        }
        else
        {
            ep->targetPos.x = ep->pos.x - 150.0f;
            ep->targetPos.y = ep->pos.y;
            ep->targetPos.z = ep->pos.z;
        }
        ep->pos.y = ep->baseY;
        ep->targetPos.y = ep->baseY;
        ep->angle = angleABf(ep->pos.x, ep->pos.z, ep->targetPos.x, ep->targetPos.z);
        ep->speed = 3.0f + frand(2.0f);
        ep->state = 1;
    }
    lbl_80f65878->flag = 1;
    return EVT_RET_CONTINUE;
}

s32 func_80c80280(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    Aa2_02Entry * ep = lbl_80f65878->entries;
    s32 i;

    for (i = 0; i < lbl_80f65878->count; i++, ep++)
    {
        if (ep->pos.x > 250.0f)
        {
            ep->targetPos.x = ep->pos.x - 50.0f;
            ep->targetPos.y = ep->pos.y;
            ep->targetPos.z = ep->pos.z;
        }
        else
        {
            ep->targetPos.x = ep->pos.x + 50.0f;
            ep->targetPos.y = ep->pos.y;
            ep->targetPos.z = ep->pos.z;
        }
        ep->pos.y = ep->baseY;
        ep->targetPos.y = ep->baseY;
        ep->angle = angleABf(ep->pos.x, ep->pos.z, ep->targetPos.x, ep->targetPos.z);
        ep->speed = (2.0f + frand(1.0f)) * 2.0f / 3.0f;
        ep->state = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c803c0(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    Aa2_02Entry * ep = lbl_80f65878->entries;
    ExtPose * pose = extGetPosePtr();
    s32 i;

    for (i = 0; i < lbl_80f65878->count; i++, ep++, pose++)
    {
        NPCEntry * npc = npcNameToPtr("jigen");
        ep->targetPos.x = npc->position.x;
        ep->targetPos.y = npc->position.y;
        ep->targetPos.y += 25.0f;
        ep->targetPos.z = npc->position.z - 10.0f;
        ep->waitTimer = irand(120);
        ep->speed = 3.0f + frand(2.0f);
        ep->rotZ = 0.0f;
        ep->rotSpeed = -10.0f + frand(20.0f);
        ep->state = 10;
        pose->flags &= ~2;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c8050c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    func_800bd97c(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c80590(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    effSetName(func_8009ad28(type, x, y, z), name);
    return EVT_RET_CONTINUE;
}

s32 func_80c8064c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    effSetName(func_8009c2b4(type, x, y, z), name);
    return EVT_RET_CONTINUE;
}

s32 func_80c80708(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    void * ptr = func_800ba430(1);
    func_800ba550(ptr, -1, "jigen");
    return EVT_RET_CONTINUE;
}

void func_80c80744(const char * param, s32 flag)
{
    if (flag != 0)
    {
        func_8004f5c8(param);
        func_8008f2a4(param);
    }
    else
    {
        func_8004f5f0(param);
        func_8008f324(param);
    }
}

s32 func_80c80790(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    s32 mode;
    mode = evtGetValue(entry, *args);
    s32 outX;
    s32 outY;
    s32 outW;
    s32 outH;

    if (mode == 0)
    {
        func_80153978((s8)*(u8 *)((u8 *)marioGetPtr() + 0x38), 1, &outX, &outY, &outW, &outH, 1);
        evtSetValue(entry, args[1], outX);
        evtSetValue(entry, args[2], outY);
        evtSetValue(entry, args[3], outW);
        evtSetValue(entry, args[4], outH);
    }
    else
    {
        f32 sx;
        f32 sy;
        f32 sz;
        Vec3 pos = *(Vec3 *)((u8 *)guideGetWork() + 0x40);
        s32 oldW;
        s32 oldH;

        marioGetScreenPos(&pos, &sx, &sy, &sz);
        func_80154694(0xdc, (s32)sx, (s32)sy, &outX, &outY, &outW, &outH);
        oldW = outW;
        oldH = outH;
        outW = (s32)((f32)outW * 1.2f);
        outH = (s32)((f32)outH * 1.2f);
        outX -= (outW - oldW) / 2;
        outY -= (outH - oldH) / 2;
        evtSetValue(entry, args[1], outX);
        evtSetValue(entry, args[2], outY + oldH / 2);
        evtSetValue(entry, args[3], outW);
        evtSetValue(entry, args[4], outH);
    }
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
