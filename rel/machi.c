#include <common.h>
#include <evt_cmd.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/rel/machi.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    s32 unk_00;
    const char * name;
    s32 unk_08;
    s32 unk_0c;
    s32 unk_10;
    const char * unk_14;
    const char * unk_18;
    const char * unk_1c;
    const char * unk_20;
    const char * destMapName;
    const char * destDoorName;
} MachiElvDesc;

typedef struct
{
    s32 flags;
    s32 elvCount;
    MachiElvDesc * elvDescs;
    u32 elvActiveMask;
    s32 caseId1[32];
    s32 caseId2[32];
    s32 unk_110;
    s32 unk_114;
    s32 unk_118;
    s32 unk_11c;
} MachiWork;

typedef struct
{
    f32 x;
    f32 y;
    f32 z;
    u8 facing;
} MachiSavedMarioPos;

typedef struct
{
    const char * name;
    f32 unk_04;
    f32 unk_08;
} MachiSizeEntry;

extern MachiWork * lbl_80d2b468;
extern EvtScriptCode lbl_80d2b5e8[];
extern f32 lbl_80d2c758[][4];
extern s32 * lbl_80d2dfac;
extern MachiSizeEntry lbl_80d2dfd8[12];
extern MachiSavedMarioPos lbl_80f64488;
extern char lbl_80f644a0[32];

extern s32 func_800e0d78(s32, s32, const char *, s32, EvtScriptCode *, void *);
extern void func_8015eebc(void);
extern void func_800533cc(s32, Vec3 *, Vec3 *, Vec3 *);
extern void * func_80094e44(s32, f32, f32, f32);
extern void func_800953e0(void *, s32, s32, s32, s32);
extern void func_80095244(void *, f32, f32, f32);
extern void func_80095258(void *, f32 *, f32 *, f32 *);
extern void func_80095288(void *, u8);
extern void func_800952d8(void *, s32);
extern void func_8009530c(void *, s32);
extern void func_80095318(void *, s32);
extern void func_800953a8(void *, s32);
extern void func_800952fc(void *, f32);
extern void * func_800ac9bc(s32, f32, f32, f32);
extern void getScreenPoint(Vec3 *, Vec3 *);
extern void func_80150478(void);
extern void func_801504b0(void);
extern void func_8004e738(s32, GXColor *);
extern s32 func_80199cf8(void);

s32 func_80c4ad58(EvtEntry * entry, bool isFirstCall);
s32 func_80c4af10(EvtEntry * entry, bool isFirstCall);
s32 func_80c4afc4(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b15c(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b204(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b23c(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b274(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b2ac(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b2cc(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b34c(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b370(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b4d0(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b5a8(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b6ec(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b7c4(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b868(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b8ec(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b958(EvtEntry * entry, bool isFirstCall);
s32 func_80c4b9d4(EvtEntry * entry, bool isFirstCall);
s32 func_80c4ba50(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bacc(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bb8c(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bc24(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bd34(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bdf0(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bf08(EvtEntry * entry, bool isFirstCall);
s32 func_80c4bfc0(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c044(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c0a0(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c180(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c1dc(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c300(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c7b0(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c814(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c8cc(EvtEntry * entry, bool isFirstCall);
s32 func_80c4c974(EvtEntry * entry, bool isFirstCall);
s32 func_80c4ca24(EvtEntry * entry, bool isFirstCall);
s32 func_80c4cad4(EvtEntry * entry, bool isFirstCall);
s32 func_80c4cb44(EvtEntry * entry, bool isFirstCall);
s32 func_80c4cb78(EvtEntry * entry, bool isFirstCall);
s32 func_80c4cc7c(EvtEntry * entry, bool isFirstCall);

s32 evt_machi_set_elv_descs(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    MachiElvDesc * descs = (MachiElvDesc *)evtGetValue(entry, args[0]);
    s32 n = evtGetValue(entry, args[1]);
    s32 i;
    (void)isFirstCall;

    if (n >= 32)
    {
        __assert2("machi.c", 82, "n < ELV_MAX", "\x93\x6f\x98\x5e\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
    }

    lbl_80d2b468->flags &= ~7;
    lbl_80d2b468->elvDescs = descs;
    lbl_80d2b468->elvCount = n;
    lbl_80d2b468->unk_110 = 0;
    lbl_80d2b468->unk_114 = 0;
    lbl_80d2b468->unk_118 = 0;
    lbl_80d2b468->unk_11c = 0;

    for (i = 0; i < n; i++, descs++)
    {
        s32 work[16];
        work[0] = (s32)descs;
        if (descs->unk_1c != NULL)
        {
            lbl_80d2b468->caseId1[i] = func_800e0d78(5, 1, descs->unk_1c, 0, lbl_80d2b5e8, work);
        }
        if (descs->unk_20 != NULL)
        {
            lbl_80d2b468->caseId2[i] = func_800e0d78(5, 1, descs->unk_20, 0, lbl_80d2b5e8, work);
        }
        hitGrpFlagOn(0, descs->unk_14, 1);
        hitGrpFlagOn(0, descs->unk_18, 1);
        lbl_80d2b468->elvActiveMask |= (1 << i);
    }

    return EVT_RET_CONTINUE;
}

s32 func_80c4ad58(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 enable = evtGetValue(entry, args[1]);
    MachiWork * wp = lbl_80d2b468;
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < wp->elvCount; i++)
    {
        if (strcmp(wp->elvDescs[i].name, name) == 0)
        {
            break;
        }
    }

    if (i >= wp->elvCount)
    {
        return EVT_RET_CONTINUE;
    }

    if (enable != 0)
    {
        if (wp->elvActiveMask & (1 << i))
        {
            return EVT_RET_CONTINUE;
        }
        MachiElvDesc * d = &wp->elvDescs[i];
        s32 work[16];
        work[0] = (s32)d;
        if (d->unk_1c != NULL)
        {
            lbl_80d2b468->caseId1[i] = func_800e0d78(5, 1, d->unk_1c, 0, lbl_80d2b5e8, work);
        }
        if (d->unk_20 != NULL)
        {
            lbl_80d2b468->caseId2[i] = func_800e0d78(5, 1, d->unk_20, 0, lbl_80d2b5e8, work);
        }
        lbl_80d2b468->elvActiveMask |= (1 << i);
    }
    else
    {
        if (!(wp->elvActiveMask & (1 << i)))
        {
            return EVT_RET_CONTINUE;
        }
        caseDelete(wp->caseId1[i]);
        caseDelete(lbl_80d2b468->caseId2[i]);
        lbl_80d2b468->elvActiveMask &= ~(1 << i);
    }

    return EVT_RET_CONTINUE;
}

s32 func_80c4af10(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    (void)isFirstCall;

    if (mode == 2)
    {
        evtSetValue(entry, args[1], lbl_80d2b468->flags);
        return EVT_RET_CONTINUE;
    }
    if (mode != 0)
    {
        lbl_80d2b468->flags |= val;
    }
    else
    {
        lbl_80d2b468->flags &= ~val;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4afc4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    MachiElvDesc * desc = (MachiElvDesc *)evtGetValue(entry, args[0]);
    s32 mode = evtGetValue(entry, args[1]);
    (void)isFirstCall;

    switch (mode)
    {
        case 0:
            evtSetValue(entry, args[2], desc->unk_08);
            evtSetValue(entry, args[3], desc->unk_0c);
            evtSetValue(entry, args[4], desc->unk_10);
            break;
        case 1:
            evtSetValue(entry, args[2], (s32)desc->unk_14);
            evtSetValue(entry, args[3], (s32)desc->unk_18);
            break;
        case 2:
            evtSetValue(entry, args[2], (s32)desc->unk_1c);
            evtSetValue(entry, args[3], (s32)desc->unk_20);
            break;
        case 3:
            evtSetValue(entry, args[2], (s32)desc->destMapName);
            evtSetValue(entry, args[3], (s32)desc->destDoorName);
            break;
        case 4:
            evtSetValue(entry, args[2], (s32)desc->name);
            break;
        case 5:
            evtSetValue(entry, args[2], lbl_80d2b468->unk_110);
            break;
        case 6:
            evtSetValue(entry, args[2], lbl_80d2b468->unk_114);
            break;
        case 7:
            evtSetValue(entry, args[2], lbl_80d2b468->unk_118);
            break;
        case 8:
            evtSetValue(entry, args[2], lbl_80d2b468->unk_11c);
            break;
    }

    return EVT_RET_CONTINUE;
}

s32 func_80c4b15c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    MachiWork * wp = lbl_80d2b468;
    MachiElvDesc * desc = wp->elvDescs;
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < wp->elvCount; i++, desc++)
    {
        if (strcmp(name, desc->name) == 0)
        {
            break;
        }
    }

    if (i >= wp->elvCount)
    {
        evtSetValue(entry, args[1], 0);
    }
    else
    {
        evtSetValue(entry, args[1], (s32)desc);
    }

    return EVT_RET_CONTINUE;
}

s32 func_80c4b204(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;
    lbl_80d2b468->unk_110 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b23c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;
    lbl_80d2b468->unk_114 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b274(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;
    lbl_80d2b468->unk_118 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b2ac(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    return (lbl_80d2b468->flags & 1) ? 0 : EVT_RET_CONTINUE;
}

s32 func_80c4b2cc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 s, c;
    (void)isFirstCall;

    sincosf(reviseAngle(*(f32 *)((u8 *)cam + 0x180) - 90.0f), &s, &c);
    evtSetFloat(entry, args[0], s);
    evtSetFloat(entry, args[1], c);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b34c(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    func_8015eebc();
    return EVT_RET_CONTINUE;
}

s32 func_80c4b370(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * cam = (u8 *)camGetPtr(CAM_ID_3D);
    Vec3 outPos1;
    Vec3 outPos2;
    Vec3 inPos;
    (void)isFirstCall;

    inPos.x = x;
    inPos.y = y;
    inPos.z = z;
    func_800533cc(0, &inPos, &outPos1, &outPos2);

    *(f32 *)(cam + 0x20c) = *(f32 *)(cam + 0x15c);
    *(f32 *)(cam + 0x210) = *(f32 *)(cam + 0x160);
    *(f32 *)(cam + 0x214) = *(f32 *)(cam + 0x164);
    *(f32 *)(cam + 0x218) = *(f32 *)(cam + 0x168);
    *(f32 *)(cam + 0x21c) = *(f32 *)(cam + 0x16c);
    *(f32 *)(cam + 0x220) = *(f32 *)(cam + 0x170);
    *(f32 *)(cam + 0x224) = outPos1.x;
    *(f32 *)(cam + 0x228) = outPos1.y;
    *(f32 *)(cam + 0x22c) = outPos1.z;
    *(f32 *)(cam + 0x230) = outPos2.x;
    *(f32 *)(cam + 0x234) = outPos2.y;
    *(f32 *)(cam + 0x238) = outPos2.z;
    *(s64 *)(cam + 0x240) = *(s64 *)((u8 *)gp + 0xf8);
    *(s32 *)(cam + 0x248) = 0;
    *(s32 *)(cam + 0x24c) = 11;
    *(s32 *)(cam + 0xe4) = 0;
    *(s16 *)(cam + 0x8) = 2;
    *(s32 *)(cam + 0x250) = 0;
    *(s32 *)(cam + 0x208) = *(s32 *)(cam + 0x158);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b4d0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    void * eff;
    (void)isFirstCall;

    eff = func_80094e44(type, x, 2.0f + y, z);
    effSetName((EffEntry *)eff, name);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b5a8(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    const char * mapName;
    Vec3 pos;
    void * eff;
    (void)isFirstCall;

    mapName = gp->mapName;
    if (strcmp(mapName, "mac_07") == 0)
    {
        mapObjGetPos("heart_01", &pos);
        pos.y = 94.17f;
        pos.z = 51.4f;
    }
    else if (strcmp(mapName, "mac_12") == 0)
    {
        mapObjGetPos("heart_01", &pos);
        pos.y = 94.17f;
        pos.z = 1500.1f;
    }
    else
    {
        mapObjGetPos("heart", &pos);
    }

    eff = func_80094e44(type, pos.x, 2.0f + pos.y, pos.z);
    effSetName((EffEntry *)eff, name);
    func_800953e0(eff, 1, 1, 1, 0);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b6ec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_80095244(eff, x, 2.0f + y, z);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4b7c4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x, y, z;
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_80095258(eff, &x, &y, &z);
    }
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c4b868(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 alpha = evtGetValue(entry, args[1]);
    EffEntry * eff;
    (void)isFirstCall;

    if (alpha < 0)
    {
        alpha = 0;
    }
    if (alpha > 255)
    {
        alpha = 255;
    }
    eff = effNameToPtr(name);
    if (eff != NULL)
    {
        func_80095288(eff, (u8)alpha);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4b8ec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_800952d8(eff, val);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4b958(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_8009530c(eff, val != 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4b9d4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_80095318(eff, val != 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4ba50(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_800953a8(eff, val != 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4bacc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 v1 = evtGetValue(entry, args[1]);
    s32 v2 = evtGetValue(entry, args[2]);
    s32 v3 = evtGetValue(entry, args[3]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        func_800953e0(eff, v1 != 0, v2 != 0, v3 != 0, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4bb8c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 flag = evtGetValue(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    (void)isFirstCall;

    if (eff != NULL)
    {
        if (flag != 0)
        {
            func_800952fc(eff, 1.0f);
        }
        else
        {
            func_800952fc(eff, 0.0f);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4bc24(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * mapName = gp->mapName;
    Vec3 pos;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_07") == 0)
    {
        mapObjGetPos("heart_01", &pos);
        pos.y = 94.17f;
        pos.z = 51.4f;
    }
    else if (strcmp(mapName, "mac_12") == 0)
    {
        mapObjGetPos("heart_01", &pos);
        pos.y = 94.17f;
        pos.z = 1500.1f;
    }
    else
    {
        mapObjGetPos("heart", &pos);
    }

    evtSetFloat(entry, args[0], pos.x);
    evtSetFloat(entry, args[1], pos.y);
    evtSetFloat(entry, args[2], pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_80c4bd34(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    void * eff;
    (void)isFirstCall;

    eff = func_800ac9bc(type, x, y, z);
    effSetName((EffEntry *)eff, name);
    return EVT_RET_CONTINUE;
}

s32 func_80c4bdf0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 seq = evtGetValue(NULL, GSW(0));
    s32 idx;
    (void)isFirstCall;

    if (seq < 11)
    {
        idx = 0;
    }
    else if (seq < 66)
    {
        idx = 1;
    }
    else if (seq < 101)
    {
        idx = 2;
    }
    else if (seq < 129)
    {
        idx = 3;
    }
    else if (seq < 179)
    {
        idx = 4;
    }
    else if (seq < 225)
    {
        idx = 5;
    }
    else
    {
        idx = (seq < 303) ? 6 : 7;
    }

    evtSetFloat(entry, args[0], lbl_80d2c758[idx][0]);
    evtSetFloat(entry, args[1], lbl_80d2c758[idx][1]);
    evtSetFloat(entry, args[2], lbl_80d2c758[idx][2]);
    evtSetFloat(entry, args[3], lbl_80d2c758[idx][3]);
    return EVT_RET_CONTINUE;
}

s32 func_80c4bf08(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    Vec3 pos;
    (void)isFirstCall;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    getScreenPoint(&pos, &pos);
    evtSetFloat(entry, args[3], pos.x);
    evtSetFloat(entry, args[4], pos.y);
    return EVT_RET_CONTINUE;
}

s32 func_80c4bfc0(EvtEntry * entry, bool isFirstCall)
{
    MarioWork * mp = marioGetPtr();
    (void)entry;
    (void)isFirstCall;

    lbl_80f64488.x = mp->position.x;
    lbl_80f64488.y = mp->position.y;
    lbl_80f64488.z = mp->position.z;
    if (*(f32 *)((u8 *)mp + 0x180) > 90.0f && *(f32 *)((u8 *)mp + 0x180) < 270.0f)
    {
        lbl_80f64488.facing = 0;
    }
    else
    {
        lbl_80f64488.facing = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4c044(EvtEntry * entry, bool isFirstCall)
{
    MarioWork * mp = marioGetPtr();
    (void)entry;
    (void)isFirstCall;

    mp->position.x = lbl_80f64488.x;
    mp->position.y = lbl_80f64488.y;
    mp->position.z = lbl_80f64488.z;
    if (lbl_80f64488.facing != 0)
    {
        func_80150478();
    }
    else
    {
        func_801504b0();
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4c0a0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 v1 = 30.0f;
    f32 v2 = 40.0f;
    u32 i;
    (void)isFirstCall;

    MachiSizeEntry * p = lbl_80d2dfd8;
    for (i = 0; i < 12; i++, p++)
    {
        if (strncmp(name, p->name, strlen(p->name)) == 0)
        {
            v1 = p->unk_04;
            v2 = p->unk_08;
            break;
        }
    }

    evtSetFloat(entry, args[1], v1);
    evtSetFloat(entry, args[2], v2);
    return EVT_RET_CONTINUE;
}

s32 func_80c4c180(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    (void)isFirstCall;

    memset(lbl_80d2dfac, 0, 4);
    *lbl_80d2dfac = val;
    return EVT_RET_CONTINUE;
}

s32 func_80c4c1dc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 minVal = evtGetValue(entry, args[0]);
    s32 maxVal = evtGetValue(entry, args[1]);
    s32 curVal = evtGetValue(entry, args[2]);
    s32 dir;
    s32 step;
    s32 nextVal;
    (void)isFirstCall;

    if (curVal < minVal + 30)
    {
        dir = 1;
    }
    else if (curVal > maxVal - 30)
    {
        dir = -1;
    }
    else
    {
        dir = (irand(1000) >= 5000) ? 1 : -1;
    }

    step = (s32)((f32)((maxVal - minVal) - 30) * frand(0.5f) + 30.0f);
    nextVal = curVal + step * dir;
    if (nextVal < minVal)
    {
        nextVal = minVal;
    }
    else if (nextVal > maxVal)
    {
        nextVal = maxVal;
    }

    evtSetValue(entry, args[3], nextVal);
    return EVT_RET_CONTINUE;
}

static const GXColor s_machiColors[8] = {
    { 0xBE, 0xBE, 0xBE, 0xFF },
    { 0xC8, 0xBC, 0x9C, 0xFF },
    { 0xC2, 0xBC, 0x86, 0xFF },
    { 0xB8, 0xBD, 0x97, 0xFF },
    { 0xB1, 0xB1, 0xB1, 0xFF },
    { 0xAB, 0xA8, 0xA1, 0xFF },
    { 0xA0, 0x9E, 0x92, 0xFF },
    { 0xA1, 0xA2, 0x9A, 0xFF },
};

s32 func_80c4c300(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    s32 frame = (s32)(*(u32 *)((u8 *)gp + 0x14) % 300);
    f32 t = intplGetValue(0, 0.0f, 1.0f, frame % 75, 75);
    s32 base = frame / 75;
    s32 i0, i1, i2, i3;
    GXColor c0, c1, c2, c3;
    f32 invT;
    (void)isFirstCall;

    if (mode == 0)
    {
        i0 = base % 4;
        i1 = (base + 1) % 4;
        i2 = (base + 2) % 4;
        i3 = (base + 3) % 4;
    }
    else
    {
        i0 = base % 4 + 4;
        i1 = (base + 1) % 4 + 4;
        i2 = (base + 2) % 4 + 4;
        i3 = (base + 3) % 4 + 4;
    }

    invT = 1.0f - t;
    c0.r = (u8)(s_machiColors[i0].r * invT + s_machiColors[i1].r * t);
    c0.g = (u8)(s_machiColors[i0].g * invT + s_machiColors[i1].g * t);
    c0.b = (u8)(s_machiColors[i0].b * invT + s_machiColors[i1].b * t);
    c0.a = 0xFF;

    c1.r = (u8)(s_machiColors[i1].r * invT + s_machiColors[i2].r * t);
    c1.g = (u8)(s_machiColors[i1].g * invT + s_machiColors[i2].g * t);
    c1.b = (u8)(s_machiColors[i1].b * invT + s_machiColors[i2].b * t);
    c1.a = 0xFF;

    c2.r = (u8)(s_machiColors[i2].r * invT + s_machiColors[i3].r * t);
    c2.g = (u8)(s_machiColors[i2].g * invT + s_machiColors[i3].g * t);
    c2.b = (u8)(s_machiColors[i2].b * invT + s_machiColors[i3].b * t);
    c2.a = 0xFF;

    c3.r = (u8)(s_machiColors[i3].r * invT + s_machiColors[i0].r * t);
    c3.g = (u8)(s_machiColors[i3].g * invT + s_machiColors[i0].g * t);
    c3.b = (u8)(s_machiColors[i3].b * invT + s_machiColors[i0].b * t);
    c3.a = 0xFF;

    {
        GXColor tmp0 = c0;
        func_8004e738(3, &tmp0);
    }
    {
        GXColor tmp1 = c1;
        func_8004e738(4, &tmp1);
    }
    {
        GXColor tmp2 = c2;
        func_8004e738(5, &tmp2);
    }
    {
        GXColor tmp3 = c3;
        func_8004e738(6, &tmp3);
    }
    return 0;
}

s32 func_80c4c7b0(EvtEntry * entry, bool isFirstCall)
{
    u8 * cam = (u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120));
    (void)entry;
    (void)isFirstCall;

    if (seqGetSeq() != SEQ_GAME)
    {
        return EVT_RET_CONTINUE;
    }
    return (*(s32 *)(cam + 0x158) == 1) ? EVT_RET_CONTINUE : 0;
}

s32 func_80c4c814(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 num = evtGetValue(entry, args[0]);
    const char * mapName = gp->mapName;
    s32 mapIdx;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_05") == 0)
    {
        mapIdx = 1;
    }
    else if (strcmp(mapName, "mac_12") != 0)
    {
        mapIdx = 3;
    }
    else
    {
        mapIdx = 2;
    }

    sprintf(lbl_80f644a0, "dokan_%02d_%02d", mapIdx, num + 1);
    evtSetValue(entry, args[1], (s32)lbl_80f644a0);
    return EVT_RET_CONTINUE;
}

s32 func_80c4c8cc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 found = 0;
    (void)isFirstCall;

    if (evtGetValue(NULL, GSWF(530)) != 0)
    {
        found = 1;
    }
    if (evtGetValue(NULL, GSWF(531)) != 0)
    {
        found = 1;
    }
    if (evtGetValue(NULL, GSWF(532)) != 0)
    {
        found = 1;
    }
    evtSetValue(entry, args[0], found);
    return EVT_RET_CONTINUE;
}

s32 func_80c4c974(EvtEntry * entry, bool isFirstCall)
{
    const char * mapName = gp->mapName;
    (void)entry;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_05") == 0)
    {
        evtSetValue(NULL, GSWF(530), 1);
    }
    else if (strcmp(mapName, "mac_12") == 0)
    {
        evtSetValue(NULL, GSWF(531), 1);
    }
    else
    {
        evtSetValue(NULL, GSWF(532), 1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4ca24(EvtEntry * entry, bool isFirstCall)
{
    const char * mapName = gp->mapName;
    (void)entry;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_05") == 0)
    {
        evtSetValue(NULL, GSWF(533), 1);
    }
    else if (strcmp(mapName, "mac_12") == 0)
    {
        evtSetValue(NULL, GSWF(534), 1);
    }
    else
    {
        evtSetValue(NULL, GSWF(535), 1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c4cad4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;
    evtSetValue(entry, args[0], strcmp(gp->mapName, "mac_12") == 0 ? 300 : 100);
    return EVT_RET_CONTINUE;
}

s32 func_80c4cb44(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    return func_80199cf8() ? 0 : EVT_RET_CONTINUE;
}

s32 func_80c4cb78(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);
    f32 pos[3][3] = {
        { -1200.0f, -1150.0f, -1050.0f },
        { -1100.0f, -1000.0f, -550.0f },
        { 1200.0f, 1150.0f, 1050.0f },
    };
    const char * mapName = gp->mapName;
    f32 result;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_05") == 0)
    {
        result = pos[0][idx];
    }
    else if (strcmp(mapName, "mac_12") != 0)
    {
        result = pos[2][idx];
    }
    else
    {
        result = pos[1][idx];
    }

    evtSetFloat(entry, args[1], result);
    return EVT_RET_CONTINUE;
}

s32 func_80c4cc7c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * mapName = gp->mapName;
    const char * s0;
    const char * s1;
    const char * s2;
    const char * s3;
    (void)isFirstCall;

    if (strcmp(mapName, "mac_05") == 0)
    {
        s0 = "aodokan_1";
        s1 = "dokan_04";
        s2 = "A2D_dokan_04";
        s3 = "A3D_dokan_04";
    }
    else if (strcmp(mapName, "mac_12") == 0)
    {
        s0 = "aodokan_1";
        s1 = "dokan_05";
        s2 = "A2D_dokan_05";
        s3 = "A3D_dokan_05";
    }
    else
    {
        s0 = "aodokan_1";
        s1 = "dokan_04";
        s2 = "A2D_dokan_04";
        s3 = "A3D_dokan_04";
    }

    evtSetValue(entry, args[0], (s32)s0);
    evtSetValue(entry, args[1], (s32)s1);
    evtSetValue(entry, args[2], (s32)s2);
    evtSetValue(entry, args[3], (s32)s3);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
