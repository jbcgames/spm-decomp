#define mtx_setup _orig_mtx_setup
#include <common.h>
#include <msl/string.h>
struct _EffEntry;
typedef void (EffFunc)(struct _EffEntry * entry);
typedef struct _EffEntry
{
    u16 flags;
    u16 type;
    s32 releaseType;
    u8 unknown_0x8[0xc - 0x8];
    void * userWork;
    EffFunc * mainFunc;
    u8 unknown_0x14[0x18 - 0x14];
    char instanceName[16];
    u8 unknown_0x28[0x2c - 0x28];
} EffEntry;
typedef struct
{
    s32 curCount;
    s32 maxCount;
} EffTypeStats;
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/tpl.h>

extern "C" {
extern s32 guideCanSearch(void);
extern f32 func_80121900(void);
extern f32 func_80121948(void);

typedef struct
{
/* 0x00 */ s16 id;
/* 0x02 */ u16 pad;
/* 0x04 */ const char * name;
} EffNameTableEntry;

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ s32 val4;
/* 0x08 */ void * ptr8;
/* 0x0C */ s32 valC;
/* 0x10 */ s32 val10;
/* 0x14 */ s32 val14;
/* 0x18 */ s32 val18;
} EffTarget;
SIZE_ASSERT(EffTarget, 0x1c)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 pos;
/* 0x10 */ Vec3 vel;
} EffTargetVec;
SIZE_ASSERT(EffTargetVec, 0x1c)

typedef struct
{
/* 0x000 */ s32 entryCount;
/* 0x004 */ EffEntry * entries;
/* 0x008 */ FileEntry * effectTpl;
/* 0x00C */ FileEntry * effectN64Tpl;
/* 0x010 */ u8 unk_0x10[0x10c];
/* 0x11C */ EffTypeStats typeStats[2];
/* 0x12C */ s32 offscreenId;
/* 0x130 */ u8 unk_0x130;
/* 0x131 */ u8 pad_0x131[3];
} EffWorkLocal;
SIZE_ASSERT(EffWorkLocal, 0x134)

extern u8 lbl_805ae800[4];
extern u8 lbl_805ae820[4];
extern EffNameTableEntry lbl_80407fe0[];

void func_8005bd04(void *);
void func_8005bf08(void);
s32 func_8005bf5c(void);
s32 func_80062d04(EffTarget *, s32);
s32 func_80062f9c(EffTarget *);
NPCEntry * evtNpcNameToPtr_NoAssert(EvtEntry *, const char *);
NPCEntry * npcNameToPtr_NoAssert(const char *);
EvtEntry * evtGetPtrID(s32);

static EffWorkLocal work;
static EffWorkLocal * wp = &work;

void effInit(void);
void effGetTexObj(s32 id, GXTexObj * out);
void func_800615cc(s32 id, FileEntry ** outTpl, s32 * outId);
void effGetTexObjN64(s32 id, GXTexObj * out);
void effAutoRelease(s32 releaseType);
EffEntry * effEntry(void);
EffEntry * effEntryType(s32 type);
void effSetName(EffEntry * entry, const char * name);
void effMain(void);
void func_80061a34(void);
s32 func_80061a44(void);
void effDelete(EffEntry * entry);
void effSoftDelete(EffEntry * entry);
EffEntry * effNameToPtr(const char * name);
EffNameTableEntry * func_80061c28(const char * name);
s32 func_80061cd0(Vec3 * pos, f32 dist);
s32 func_80061d78(void);
void func_80061e18(const char * typeName, EffEntry ** outList, s32 * inOutMax);
s32 func_800630b8(const EffTarget * src, s32 a, s32 b, s32 c);
void func_80063130(const EffTarget * src, s32 a);
void func_80063198(EffTarget * t);
s32 func_800631a4(EffTarget * t);
void func_800631ac(EffTarget * t);
void func_800631b8(EffTarget * t, s32 evtId, const char * npcName);
void func_80063290(EffTargetVec * t, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz);
void func_800632ec(EffTarget * t, s32 val);
void func_800632fc(EffTarget * t);
s32 func_80063308(EffTarget * t);
void func_80063374(const char * name);
void func_8006339c(const char * name);
s32 func_800633fc(void);


#line 1 "effdrv.c"

void effInit(void)
{
    wp->entryCount = 512;
    wp->entries = (EffEntry *)__memAlloc(0, (u32)(wp->entryCount * (s32)sizeof(EffEntry)));
    wp->effectTpl = NULL;
    wp->effectN64Tpl = NULL;
    wp->typeStats[0].curCount = 0;
    wp->typeStats[0].maxCount = wp->entryCount;
    wp->typeStats[1].curCount = 0;
    wp->typeStats[1].maxCount = 32;
    wp->offscreenId = -1;
    func_8005bd04(wp->unk_0x10);
    wp->unk_0x130 = 0;
}

void effGetTexObj(s32 id, GXTexObj * out)
{
    FileEntry * tpl = wp->effectTpl;
    if (tpl == NULL)
    {
        GXInitTexObj(out, lbl_805ae800, 1, 1, 0, 0, 0, 0);
    }
    else
    {
        TPLGetGXTexObjFromPalette((TPLHeader *)tpl->sp->data, out, (u32)id);
    }
}

void func_800615cc(s32 id, FileEntry ** outTpl, s32 * outId)
{
    *outTpl = wp->effectTpl;
    *outId = id;
}

void effGetTexObjN64(s32 id, GXTexObj * out)
{
    FileEntry * tpl = wp->effectN64Tpl;
    if (tpl == NULL)
    {
        GXInitTexObj(out, lbl_805ae820, 1, 1, 0, 0, 0, 0);
    }
    else
    {
        TPLGetGXTexObjFromPalette((TPLHeader *)tpl->sp->data, out, (u32)id);
    }
}

void effAutoRelease(s32 releaseType)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * entry = wp->entries;

    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && entry->releaseType == releaseType)
        {
            effDelete(entry);
        }
    }
}

EffEntry * effEntry(void)
{
    return effEntryType(0);
}

EffEntry * effEntryType(s32 type)
{
    s32 i;
    s32 n = wp->entryCount;
    if (wp->typeStats[type].curCount >= wp->typeStats[type].maxCount)
    {
        if (type == 0)
        {
            SPM_ASSERT_(1746, 0, "EFFのエントリ最大数 をこえた");
        }
        return NULL;
    }
    wp->typeStats[type].curCount++;

    EffEntry * entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if (entry->flags == 0)
        {
            break;
        }
    }
    if (i >= n)
    {
        if (type == 0)
        {
            SPM_ASSERT_(1760, 0, "EFFのエントリ最大数 をこえた");
        }
        return NULL;
    }

    entry->flags = 1;
    entry->releaseType = (*(s32 *)((u8 *)gp + 0xc4) != 0) ? 1 : 0;
    *(const char **)((u8 *)entry + 0x14) = NULL;
    entry->type = (u16)type;
    *(void **)((u8 *)entry + 0x8) = NULL;
    entry->userWork = NULL;
    entry->mainFunc = NULL;
    entry->instanceName[0] = '\0';
    *(void **)((u8 *)entry + 0x28) = NULL;
    return entry;
}

void effSetName(EffEntry * entry, const char * name)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * cur = wp->entries;

    for (i = 0; i < n; i++, cur++)
    {
        if (cur->flags != 0 && strcmp(cur->instanceName, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(1814, i == n, "名前が重複(Eff) [ %s ]", name ? name : "no name\n");
    strcpy(entry->instanceName, name);
}

void effMain(void)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * entry = wp->entries;

    for (i = 0; i < n; i++, entry++)
    {
        s32 rel = entry->releaseType;
        if (rel != 2)
        {
            if (*(s32 *)((u8 *)gp + 0xc4) != 0)
            {
                if (rel != 1)
                {
                    continue;
                }
            }
            else
            {
                if (rel != 0)
                {
                    continue;
                }
            }
        }
        if ((entry->flags & 1) && entry->mainFunc != NULL)
        {
            entry->mainFunc(entry);
        }
    }

    if (seqGetSeq() != 1 && wp->unk_0x130 == 0)
    {
        return;
    }

    if (wp->effectTpl == NULL)
    {
        if (fileAsyncf(4, 0, "%s/eff/effect.tpl", getSpmarioDVDRoot()))
        {
            wp->effectTpl = fileAllocf(4, "%s/eff/effect.tpl", getSpmarioDVDRoot());
        }
    }
    if (wp->effectN64Tpl == NULL)
    {
        if (fileAsyncf(4, 0, "%s/eff/effect_n64.tpl", getSpmarioDVDRoot()))
        {
            wp->effectN64Tpl = fileAllocf(4, "%s/eff/effect_n64.tpl", getSpmarioDVDRoot());
        }
    }
    func_8005bf08();
}

void func_80061a34(void)
{
    wp->unk_0x130 = 1;
}

s32 func_80061a44(void)
{
    if (wp->effectTpl == NULL)
    {
        return 0;
    }
    if (wp->effectN64Tpl != NULL)
    {
        return func_8005bf5c();
    }
    return 0;
}

void effDelete(EffEntry * entry)
{
    if (entry != NULL && entry->flags != 0)
    {
        if (*(void **)((u8 *)entry + 0x28) != NULL)
        {
            __memFree(4, *(void **)((u8 *)entry + 0x28));
        }
        __memFree(4, entry->userWork);
        entry->flags = 0;
        wp->typeStats[entry->type].curCount--;
    }
}

void effSoftDelete(EffEntry * entry)
{
    if (entry != NULL && entry->flags != 0)
    {
        if (entry->flags & 2)
        {
            entry->flags |= 4;
        }
        else
        {
            effDelete(entry);
        }
    }
}

EffEntry * effNameToPtr(const char * name)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * entry = wp->entries;

    for (i = 0; i < n; i++, entry++)
    {
        if (entry->flags != 0 && strcmp(entry->instanceName, name) == 0)
        {
            break;
        }
    }
    if (i >= n)
    {
        return NULL;
    }
    return entry;
}

EffNameTableEntry * func_80061c28(const char * name)
{
    EffNameTableEntry * p = lbl_80407fe0;
    s32 i = 0;
    while (p->id != -1)
    {
        if (strcmp(p->name, name) == 0)
        {
            return &lbl_80407fe0[i];
        }
        p++;
        i++;
    }
    SPM_ASSERT_(1966, 0, "指定された名前のエフェクトは存在しない '%s'\n", name);
    return NULL;
}

s32 func_80061cd0(Vec3 * pos, f32 dist)
{
    EffEntry * entry = wp->entries;
    s32 i;
    s32 count = 0;
    for (i = 0; i < wp->entryCount; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp("Fire", *(const char **)((u8 *)entry + 0x14)) == 0)
        {
            if (((f32 (*)(Vec3 *, Vec3 *))PSVECDistance)((Vec3 *)((u8 *)entry->userWork + 4), pos) < dist)
            {
                count++;
            }
        }
    }
    return count;
}

s32 func_80061d78(void)
{
    EffEntry * entry;
    s32 i;
    s32 count = 0;
    for (i = 0, entry = wp->entries; i < wp->entryCount; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp("kamere_flash", *(const char **)((u8 *)entry + 0x14)) == 0)
        {
            u8 * uw = (u8 *)entry->userWork;
            if (*(s32 *)(uw + 0x10) < 60)
            {
                count++;
            }
            else if (*(u8 *)(uw + 0x1c) > 0xaf)
            {
                count++;
            }
        }
    }
    return count;
}

void func_80061e18(const char * typeName, EffEntry ** outList, s32 * inOutMax)
{
    EffEntry * entry;
    s32 i;
    s32 maxCount = *inOutMax;
    *inOutMax = 0;
    entry = wp->entries;
    for (i = 0; i < wp->entryCount; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(typeName, *(const char **)((u8 *)entry + 0x14)) == 0)
        {
            outList[(*inOutMax)++] = entry;
            if (*inOutMax >= maxCount)
            {
                break;
            }
        }
    }
}

s32 func_800630b8(const EffTarget * src, s32 a, s32 b, s32 c)
{
    EffTarget tmp = *src;
    if (tmp.type != 2)
    {
        return 0;
    }
    tmp.valC = a;
    tmp.val10 = b;
    return func_80062d04(&tmp, c);
}

void func_80063130(const EffTarget * src, s32 a)
{
    EffTarget tmp = *src;
    if (tmp.type == 2)
    {
        tmp.valC = a;
    }
    func_80062f9c(&tmp);
}

void func_80063198(EffTarget * t)
{
    t->type = 0;
}

s32 func_800631a4(EffTarget * t)
{
    return t->type;
}

void func_800631ac(EffTarget * t)
{
    t->type = 1;
}

void func_800631b8(EffTarget * t, s32 evtId, const char * npcName)
{
    s32 ok = 1;
    EvtEntry * evt;

    t->type = 2;
    t->val10 = 0;
    evt = NULL;
    t->valC = -1;
    if (evtId >= 0)
    {
        evt = evtGetPtrID(evtId);
        ok = (evt != NULL);
    }
    if (ok)
    {
        NPCEntry * npc;
        if (evt != NULL)
        {
            npc = evtNpcNameToPtr_NoAssert(evt, npcName);
        }
        else
        {
            npc = npcNameToPtr_NoAssert(npcName);
        }
        if (npc == (NPCEntry *)marioGetPtr())
        {
            t->type = 1;
        }
        else
        {
            t->val4 = *(s32 *)npc;
            t->ptr8 = npc;
        }
    }
    else
    {
        t->val4 = 0;
        t->ptr8 = NULL;
    }
}

void func_80063290(EffTargetVec * t, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz)
{
    Vec3 pos;
    Vec3 vel;
    t->type = 3;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    t->pos = pos;
    vel.x = vx;
    vel.y = vy;
    vel.z = vz;
    t->vel = vel;
}

void func_800632ec(EffTarget * t, s32 val)
{
    t->type = 4;
    t->val4 = val;
}

void func_800632fc(EffTarget * t)
{
    t->type = 5;
}

s32 func_80063308(EffTarget * t)
{
    if (t->type == 1)
    {
        return 5;
    }
    if (t->type == 2)
    {
        NPCEntry * npc = (NPCEntry *)t->ptr8;
        s32 valid = 0;
        if (*(s32 *)npc == t->val4 && (*(u32 *)((u8 *)npc + 8) & 1))
        {
            valid = 1;
        }
        npc = valid ? npc : NULL;
        if (npc != NULL)
        {
            return *(s32 *)((u8 *)npc + 0x298);
        }
    }
    return 5;
}

void func_80063374(const char * name)
{
    wp->offscreenId = ((s32 (*)(const char *))offscreenNameToId)(name);
}

void func_8006339c(const char * name)
{
    s32 id = ((s32 (*)(const char *))offscreenNameToId)(name);
    if (wp->offscreenId != -1)
    {
        SPM_ASSERT_(3018, wp->offscreenId == id, "違うものを消そうとしています");
        wp->offscreenId = -1;
    }
}

s32 func_800633fc(void)
{
    return wp->offscreenId;
}


extern s32 lbl_805afe58;
extern s32 lbl_805afe5c;
extern s32 lbl_805afe60;
extern s32 lbl_805afe64;
extern s32 lbl_805afe68;
extern s32 lbl_805afe6c;
extern s32 lbl_805afe70;
extern s32 lbl_805afe74;
extern s32 lbl_805afe78;

s32 func_80062f9c(EffTarget * target)
{
    u8 * arg = (u8 *)target;
    s32 type = *(s32 *)(arg + 0);
    u8 * npc;
    s32 valid;
    s32 partId;
    if (type == 0)
        return lbl_805afe58;
    if (type == 1)
        return lbl_805afe5c;
    if (type == 4)
        return lbl_805afe60;
    if (type == 5)
        return lbl_805afe64;
    if (type == 3)
        return lbl_805afe68;
    if (type == 2 && *(u8 **)(arg + 8) == NULL)
        return lbl_805afe6c;
    npc = *(u8 **)(arg + 8);
    valid = 0;
    if (*(s32 *)(npc + 0) == *(s32 *)(arg + 4) && (*(u32 *)(npc + 8) & 1U))
        valid = 1;
    npc = valid ? npc : NULL;
    if (npc == NULL)
        return lbl_805afe70;
    partId = *(s32 *)(arg + 0xc);
    if (partId < 0)
        return *(s32 *)(npc + 0xfc);
    {
        u8 * part = *(u8 **)(npc + 0x714);
        if (part != NULL)
        {
            if (partId >= 0)
                part = (u8 *)npcGetPartById((NPCEntry *)npc, (u32)partId);
            if (part == NULL)
                return lbl_805afe74;
            return *(s32 *)(part + 0x10c);
        }
    }
    return lbl_805afe78;
}


extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);
extern void *animPoseGetAnimPosePtr(s32 poseId);
extern void animPoseWorldMatrixEvalOn(s32 poseId);

#undef mtx_setup
extern void mtx_setup(s32, void *, void *, void *, s32, void *, void *, s32);
s32 func_80062d04(EffTarget *argIn, s32 outMtxInt) {
    s32 type = argIn->type;
    u8 *arg = (u8 *)argIn;
    void *outMtx = (void *)outMtxInt;
    u8 *part;
    u8 *npc;
    s32 partId;

    if (type == 0) {
        return 0;
    }
    if (type == 1) {
        PSMTXCopy(*(Mtx34 *)((u8 *)marioGetPtr() + 0x130c), *(Mtx34 *)outMtx);
        return 1;
    }
    if (type == 4) {
        return 0;
    }
    if (type == 5) {
        return 0;
    }
    if (type == 3) {
        PSMTXTrans(*(Mtx34 *)outMtx, *(f32 *)(arg + 4), *(f32 *)(arg + 8), *(f32 *)(arg + 0xc));
        return 1;
    }
    if (type == 2 && *(void **)(arg + 8) == NULL) {
        return 0;
    }

    npc = *(u8 **)(arg + 8);
    {
        s32 ok = 0;
        if (*(s32 *)npc == *(s32 *)(arg + 4) && (*(u32 *)(npc + 8) & 1U)) {
            ok = 1;
        }
        npc = ok ? npc : NULL;
    }
    if (npc == NULL) {
        return 0;
    }

    partId = *(s32 *)(arg + 0xc);
    if (partId < 0) {
        mtx_setup(*(s32 *)(npc + 0x298), npc, NULL, npc + 0x44, *(s32 *)(npc + 0x508), npc + 0x2a0, npc + 0x2a0, 0);
        PSMTXCopy(*(Mtx34 *)(npc + 0x118), *(Mtx34 *)outMtx);
        if (*(const char **)(arg + 0x10) != NULL) {
            s32 poseId = *(s32 *)(npc + 0x44);
            s32 grpIdx = animPoseGetGroupIdx(poseId, *(const char **)(arg + 0x10));
            if (grpIdx >= 0) {
                u8 *pose = (u8 *)animPoseGetAnimPosePtr(poseId);
                if (*(u32 *)pose & 0x80U) {
                    PSMTXCopy(*(Mtx34 *)(*(u8 **)(*(u8 **)(pose + 0x17c)) + grpIdx * 0x30), *(Mtx34 *)outMtx);
                } else {
                    animPoseWorldMatrixEvalOn(poseId);
                }
            }
        }
        return 1;
    } else {
        part = *(u8 **)(npc + 0x714);
        if (part != NULL) {
            if (partId >= 0) {
                part = (u8 *)npcGetPartById((NPCEntry *)npc, (u32)partId);
            }
            if (part == NULL) {
                return 0;
            }
            mtx_setup(*(s32 *)(npc + 0x298), npc, part, part + 0x54, *(s32 *)(part + 0x48), part + 8, npc + 0x2a0, 0);
            PSMTXCopy(*(Mtx34 *)(part + 0x128), *(Mtx34 *)outMtx);
            if (*(const char **)(arg + 0x10) != NULL) {
                s32 poseId = (*(s32 *)(arg + 0xc) >= 0) ? *(s32 *)(part + 0x54) : *(s32 *)(npc + 0x44);
                s32 grpIdx = animPoseGetGroupIdx(poseId, *(const char **)(arg + 0x10));
                if (grpIdx >= 0) {
                    u8 *pose = (u8 *)animPoseGetAnimPosePtr(poseId);
                    if (*(u32 *)pose & 0x80U) {
                        PSMTXCopy(*(Mtx34 *)(*(u8 **)(*(u8 **)(pose + 0x17c)) + grpIdx * 0x30), *(Mtx34 *)outMtx);
                    } else {
                        animPoseWorldMatrixEvalOn(poseId);
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}


extern u8 *camGetPtr(s32 id);
extern s32 camCheck3d(s32 id);
extern u8 *guideGetWork(void);
extern f32 lbl_80327f38[];
typedef struct {
    Vec3 right;
    Vec3 up;
} EffGravBasis;
extern EffGravBasis lbl_80327f48[];

s32 func_80061eb8(u8 *arg, s32 mode, f32 *outX, f32 *outY, f32 *outZ, Vec3 *outOff,
                  f32 *outScaleX, f32 *outScaleY, f32 *outScaleZ, f32 *outRotY, f32 *outRotZ,
                  f32 offX, f32 offY);

s32 func_80061eb8(u8 *arg, s32 mode, f32 *outX, f32 *outY, f32 *outZ, Vec3 *outOff,
                  f32 *outScaleX, f32 *outScaleY, f32 *outScaleZ, f32 *outRotY, f32 *outRotZ,
                  f32 offX, f32 offY) {
    Vec3 basePos;
    f32 w, h, d;
    f32 rotY;
    s32 valid;
    s32 grav;
    s32 type = *(s32 *)arg;

    if (type == 0) {
        return 0;
    }

    d = 0.0f;
    valid = 1;
    if (type == 1) {
        u8 *mp = (u8 *)marioGetPtr();
        u8 *mp2 = (u8 *)marioGetPtr();
        basePos.x = *(f32 *)(mp2 + 0x5c);
        basePos.y = *(f32 *)(mp2 + 0x60);
        basePos.z = *(f32 *)(mp2 + 0x64);
        w = marioGetHitboxWidthRaw();
        h = marioGetHitboxHeightRaw();
        grav = marioGetGravity();
        if (mode != 0) {
            rotY = *(f32 *)(mp + 0x184);
        } else {
            rotY = -*(f32 *)(((u8 *(*)(s32))camGetPtr)(5) + 0x180);
            if (*(f32 *)(mp + 0x184) > 90.0f || *(f32 *)(mp + 0x184) < -90.0f) {
                rotY += 180.0f;
            }
        }
        w *= ((f32 (*)(void))func_80126e1c)();
        h *= ((f32 (*)(void))func_80126e1c)();
    } else if (type == 4) {
        u8 *mp = (u8 *)marioGetPtr();
        u8 *fairy = (u8 *)fairyIdToPtr(*(s32 *)(arg + 4));
        if (fairy == NULL) {
            valid = 0;
        } else {
            basePos.x = *(f32 *)(fairy + 0x48);
            basePos.y = *(f32 *)(fairy + 0x4c);
            basePos.z = *(f32 *)(fairy + 0x50);
            w = ((f32 (*)(void))func_8011f2d4)();
            h = ((f32 (*)(u8 *))func_8011f320)(fairy);
            grav = marioGetGravity();
            if (mode != 0) {
                rotY = *(f32 *)(mp + 0x184);
            } else {
                rotY = -*(f32 *)(((u8 *(*)(s32))camGetPtr)(5) + 0x180);
                if (*(f32 *)(mp + 0x184) > 90.0f || *(f32 *)(mp + 0x184) < -90.0f) {
                    rotY += 180.0f;
                }
            }
        }
    } else if (type == 5) {
        u8 *mp = (u8 *)marioGetPtr();
        u8 *gw = ((u8 *(*)(void))guideGetWork)();
        if (gw == NULL || !((s32 (*)(void))guideCanSearch)()) {
            valid = 0;
        } else {
            basePos.x = *(f32 *)(gw + 0x40);
            basePos.y = *(f32 *)(gw + 0x44);
            basePos.z = *(f32 *)(gw + 0x48);
            w = ((f32 (*)(void))func_80121900)();
            h = ((f32 (*)(void))func_80121948)();
            grav = marioGetGravity();
            if (mode != 0) {
                rotY = *(f32 *)(mp + 0x184);
            } else {
                rotY = -*(f32 *)(((u8 *(*)(s32))camGetPtr)(5) + 0x180);
                if (*(f32 *)(mp + 0x184) > 90.0f || *(f32 *)(mp + 0x184) < -90.0f) {
                    rotY += 180.0f;
                }
            }
        }
    } else if (type == 3) {
        rotY = d;
        grav = 0;
        basePos.x = *(f32 *)(arg + 4);
        basePos.y = *(f32 *)(arg + 8);
        basePos.z = *(f32 *)(arg + 0xc);
        w = *(f32 *)(arg + 0x10);
        h = *(f32 *)(arg + 0x14);
    } else if (type == 2) {
        u8 *npc = *(u8 **)(arg + 8);
        if (npc != NULL) {
            {
                s32 ok = 0;
                if (*(s32 *)npc == *(s32 *)(arg + 4) && (*(u32 *)(npc + 8) & 1U)) {
                    ok = 1;
                }
                npc = ok ? npc : NULL;
            }
            marioGetPtr();
            if (npc == NULL) {
                valid = 0;
            } else {
                Vec3 minPos, maxPos;
                ((void (*)(u8 *, Vec3 *, Vec3 *))func_801c5140)(npc, &minPos, &maxPos);
                w = maxPos.x - minPos.x;
                h = maxPos.y - minPos.y;
                d = maxPos.z - minPos.z;
                basePos.x = 0.5f * (maxPos.x + minPos.x);
                basePos.y = minPos.y;
                basePos.z = 0.5f * (maxPos.z + minPos.z);
                if (!(*(u32 *)(npc + 8) & 0x00080000U)) {
                    d = 20.0f;
                }
                grav = ((s32 (*)(u8 *))func_801c38d4)(npc);
                if (mode != 0) {
                    rotY = *(f32 *)(npc + 0x500);
                    if (((s32 (*)(s32))camCheck3d)(5) != 0 && *(s32 *)(npc + 0x2ec) != 1) {
                        rotY += 90.0f;
                    } else if (((s32 (*)(s32))camCheck3d)(5) == 0 && *(s32 *)(npc + 0x2ec) != 0) {
                        rotY -= 90.0f;
                    }
                } else {
                    if (*(s32 *)(npc + 0x2ec) == 1) {
                        rotY = -90.0f;
                    } else {
                        rotY = 0.0f;
                    }
                    if (*(s32 *)(npc + 0x508) == 1) {
                        rotY += 180.0f;
                    }
                }
            }
        }
    }

    if (valid != 0) {
        f32 sx = w * offX;
        f32 sy = h * offY;
        *outRotZ = lbl_80327f38[grav];
        *outRotY = rotY;
        EffGravBasis *b = &lbl_80327f48[grav];
        if (outOff == NULL) {
            f32 ox = b->right.x * sx + basePos.x;
            f32 oy = b->right.y * sx + basePos.y;
            ox = b->up.x * sy + ox;
            oy = b->up.y * sy + oy;
            *outX = ox;
            *outY = oy;
            *outZ = basePos.z;
        } else {
            *outX = basePos.x;
            *outY = basePos.y;
            *outZ = basePos.z;
            outOff->x = sx;
            outOff->y = sy;
            outOff->z = 0.0f;
        }
        if (outScaleX != NULL) {
            *outScaleX = w / 20.0f;
        }
        if (outScaleY != NULL) {
            *outScaleY = h / 39.0f;
        }
        if (outScaleZ != NULL) {
            *outScaleZ = d / 20.0f;
        }
        return 1;
    }
    return 0;
}



extern const u8 effdrv_rodata_pad0[0x980];
const u8 effdrv_rodata_pad0[0x980] = { 1 };
s32 func_800623f8(u8 *target, s32 flipFlag, f32 (*outMtx)[4], Vec3 *outRight, Vec3 *outUp, f32 offX, f32 offY, f32 offZ, f32 scaleX, f32 scaleY, f32 scaleZ);
s32 func_800623f8(u8 *target, s32 flipFlag, f32 (*outMtx)[4], Vec3 *outRight, Vec3 *outUp, f32 offX, f32 offY, f32 offZ, f32 scaleX, f32 scaleY, f32 scaleZ) {
    Vec3 pos;
    Vec3 tmp;
    Vec3 vx;
    Vec3 vy;
    Vec3 vz;
    Vec3 camDir;
    f32 w;
    f32 h;
    s32 type = *(s32 *)target;

    if (type == 0) {
        return 0;
    } else if (type == 1) {
        u8 *mp = (u8 *)marioGetPtr();
        s32 grav = marioGetGravity();
        f32 dispDir = *(f32 *)(mp + 0x180);
        s32 flip = 0;
        static const f32 rotTbl[4] = { 0.0f, 180.0f, -90.0f, 90.0f };
        f32 gravRot = rotTbl[grav];
        f32 rotZ[3][4];
        f32 rotY[3][4];

        pos = *(Vec3 *)((u8 *)marioGetPtr() + 0x5c);
        w = marioGetHitboxWidthRaw();
        h = marioGetHitboxHeightRaw();
        w *= ((f32 (*)(void))func_80126e1c)();
        h *= ((f32 (*)(void))func_80126e1c)();
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotZ, 'z', 0.01745329238474369f * gravRot);
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotY, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXConcat)(rotZ, rotY, outMtx);
        if (dispDir > 90.0f || dispDir < -90.0f) {
            flip ^= 1;
        }
        if ((gravRot == -90.0f || gravRot == 180.0f) && camCheck3d(5) == 0) {
            flip ^= 1;
        }
        if (flip != 0) {
            ((void (*)(void *, f32, f32, f32))PSMTXScale)(rotY, -1.0f, 1.0f, 1.0f);
            ((void (*)(const void *, const void *, void *))PSMTXConcat)(outMtx, rotY, outMtx);
        }
        outMtx[0][3] = pos.x;
        outMtx[1][3] = pos.y;
        outMtx[2][3] = pos.z;
    } else if (type == 4) {
        u8 *mp = (u8 *)marioGetPtr();
        f32 dispDir;
        static const f32 rotTbl[4] = { 0.0f, 180.0f, -90.0f, 90.0f };
        f32 gravRot = rotTbl[marioGetGravity()];
        s32 flip = 0;
        dispDir = *(f32 *)(mp + 0x180);
        u8 *fp = (u8 *)fairyIdToPtr(*(s32 *)(target + 4));
        f32 rotZ[3][4];
        f32 rotY[3][4];

        if (fp == NULL) {
            return 0;
        }
        pos = *(Vec3 *)(fp + 0x48);
        w = ((f32 (*)(void *))func_8011f2d4)(fp);
        h = ((f32 (*)(void *))func_8011f320)(fp);
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotZ, 'z', 0.01745329238474369f * gravRot);
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotY, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXConcat)(rotZ, rotY, outMtx);
        if (dispDir > 90.0f || dispDir < -90.0f) {
            flip ^= 1;
        }
        if ((gravRot == -90.0f || gravRot == 180.0f) && camCheck3d(5) == 0) {
            flip ^= 1;
        }
        if (flip != 0) {
            ((void (*)(void *, f32, f32, f32))PSMTXScale)(rotY, -1.0f, 1.0f, 1.0f);
            ((void (*)(const void *, const void *, void *))PSMTXConcat)(outMtx, rotY, outMtx);
        }
        outMtx[0][3] = pos.x;
        outMtx[1][3] = pos.y;
        outMtx[2][3] = pos.z;
    } else if (type == 5) {
        u8 *mp = (u8 *)marioGetPtr();
        s32 grav = marioGetGravity();
        f32 dispDir = *(f32 *)(mp + 0x180);
        s32 flip = 0;
        static const f32 rotTbl[4] = { 0.0f, 180.0f, -90.0f, 90.0f };
        f32 gravRot = rotTbl[grav];
        u8 *gw = (u8 *)guideGetWork();
        f32 rotZ[3][4];
        f32 rotY[3][4];

        if (gw == NULL || guideCanSearch() == 0) {
            return 0;
        }
        pos = *(Vec3 *)(gw + 0x40);
        w = func_80121900();
        h = func_80121948();
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotZ, 'z', 0.01745329238474369f * gravRot);
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotY, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXConcat)(rotZ, rotY, outMtx);
        if (dispDir > 90.0f || dispDir < -90.0f) {
            flip ^= 1;
        }
        if ((gravRot == -90.0f || gravRot == 180.0f) && camCheck3d(5) == 0) {
            flip ^= 1;
        }
        if (flip != 0) {
            ((void (*)(void *, f32, f32, f32))PSMTXScale)(rotY, -1.0f, 1.0f, 1.0f);
            ((void (*)(const void *, const void *, void *))PSMTXConcat)(outMtx, rotY, outMtx);
        }
        outMtx[0][3] = pos.x;
        outMtx[1][3] = pos.y;
        outMtx[2][3] = pos.z;
    } else if (type == 3) {
        f32 rotY[3][4];
        ((void (*)(void *, f32, f32, f32))PSMTXTrans)(outMtx, *(f32 *)(target + 4), *(f32 *)(target + 8), *(f32 *)(target + 0xc));
        ((void (*)(void *, char, f32))PSMTXRotRad)(rotY, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXConcat)(outMtx, rotY, outMtx);
        w = *(f32 *)(target + 0x10);
        h = *(f32 *)(target + 0x14);
    } else if (type == 2) {
        u8 *npc = *(u8 **)(target + 8);
        s32 valid = 0;
        if (*(s32 *)npc == *(s32 *)(target + 4) && (*(u32 *)(npc + 8) & 1U)) {
            valid = 1;
        }
        npc = valid ? npc : NULL;
        if (npc == NULL) {
            return 0;
        }
        w = ((f32 (*)(void *))func_801c38a4)(npc);
        h = ((f32 (*)(void *))func_801c38b4)(npc);
        if (*(s32 *)(target + 0xc) < 0) {
            if (!(*(u32 *)(npc + 0x88) & 1U)) {
                return 0;
            }
            ((void (*)(const void *, void *))PSMTXCopy)((const void *)(npc + 0x118), outMtx);
        } else {
            u8 *part = *(u8 **)(npc + 0x714);
            if (part == NULL) {
                return 0;
            }
            if (*(s32 *)(target + 0xc) >= 0) {
                part = (u8 *)((void *(*)(void *, s32))npcGetPartById)(npc, *(s32 *)(target + 0xc));
            }
            if (part == NULL) {
                return 0;
            }
            if (!(*(u32 *)(part + 0x98) & 1U)) {
                return 0;
            }
            ((void (*)(const void *, void *))PSMTXCopy)((const void *)(part + 0x128), outMtx);
        }
        if (camCheck3d(5) == 0 && *(s32 *)(npc + 0x2ec) == 1 && !(*(u32 *)(npc + 8) & 0x00080000U)) {
            return 0;
        }
    }

    pos.x = outMtx[0][3];
    pos.y = outMtx[1][3];
    pos.z = outMtx[2][3];
    vx.x = outMtx[0][0];
    vx.y = outMtx[0][1];
    vx.z = outMtx[0][2];
    vy.x = outMtx[1][0];
    vy.y = outMtx[1][1];
    vy.z = outMtx[1][2];
    vz.x = outMtx[2][0];
    vz.y = outMtx[2][1];
    vz.z = outMtx[2][2];

    camDir.x = *(f32 *)((u8 *)camGetPtr(5) + 0x74);
    camDir.y = *(f32 *)((u8 *)camGetPtr(5) + 0x78);
    camDir.z = *(f32 *)((u8 *)camGetPtr(5) + 0x7c);

    if (vz.x * camDir.x + vz.y * camDir.y + vz.z * camDir.z < 0.0f) {
        vz.x *= -1.0f;
        vz.y *= -1.0f;
        vz.z *= -1.0f;
        vx.x *= -1.0f;
        vx.y *= -1.0f;
        vx.z *= -1.0f;
    }

    vx.x *= -1.0f;
    vx.y *= -1.0f;
    vx.z *= -1.0f;

    if (outRight != NULL) {
        *outRight = vx;
    }
    if (outUp != NULL) {
        *outUp = vy;
    }

    pos.x += vx.x * (offX * w);
    pos.y += vx.y * (offX * w);
    pos.z += vx.z * (offX * w);
    pos.x += vy.x * (offY * h);
    pos.y += vy.y * (offY * h);
    pos.z += vy.z * (offY * h);
    pos.x += vz.x * (offZ * w);
    pos.y += vz.y * (offZ * w);
    pos.z += vz.z * (offZ * w);

    if (flipFlag != 0) {
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECCrossProduct)(&vy, &vz, &vx);
        outMtx[0][0] = vx.x;
        outMtx[0][1] = vx.y;
        outMtx[0][2] = vx.z;
    }

    tmp.x = outMtx[0][0];
    tmp.y = outMtx[0][1];
    tmp.z = outMtx[0][2];
    ((void (*)(const Vec3 *, Vec3 *))PSVECNormalize)(&tmp, &tmp);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)(&tmp, &tmp, scaleX);

    tmp.x = outMtx[1][0];
    tmp.y = outMtx[1][1];
    tmp.z = outMtx[1][2];
    ((void (*)(const Vec3 *, Vec3 *))PSVECNormalize)(&tmp, &tmp);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)(&tmp, &tmp, scaleY);

    tmp.x = outMtx[2][0];
    tmp.y = outMtx[2][1];
    tmp.z = outMtx[2][2];
    ((void (*)(const Vec3 *, Vec3 *))PSVECNormalize)(&tmp, &tmp);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)(&tmp, &tmp, scaleZ);

    outMtx[0][3] = pos.x;
    outMtx[1][3] = pos.y;
    outMtx[2][3] = pos.z;

    return 1;
}

}
