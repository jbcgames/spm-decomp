#include <common.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#define func_8006f7cc _hdr_func_8006f7cc
#define func_8006f884 _hdr_func_8006f884
#define hitBindUpdate _hdr_hitBindUpdate
#include <spm/hitdrv.h>
#undef func_8006f7cc
#undef func_8006f884
#undef hitBindUpdate
#include <spm/mario.h>
#include <spm/system.h>

extern "C" {

void func_8006f7cc(s32 param_1, f32 x, f32 y, f32 z);
void func_8006f884(s32 param_1, f32 x, f32 y, f32 z);
void hitBindUpdate(const char * hitName);

s32 func_800eab1c(EvtEntry * entry, bool isFirstCall);
s32 func_800eabb8(EvtEntry * entry, bool isFirstCall);
s32 evt_hitobj_onoff(EvtEntry * entry, bool isFirstCall);
s32 func_800ead20(EvtEntry * entry, bool isFirstCall);
s32 func_800eadec(EvtEntry * entry, bool isFirstCall);
void func_800eaed0(HitObj * hit, s32 val);
s32 func_800eb15c(EvtEntry * entry, bool isFirstCall);
s32 evt_hit_bind_mapobj(EvtEntry * entry, bool isFirstCall);
s32 evt_hit_bind_update(EvtEntry * entry, bool isFirstCall);
s32 func_800eb564(EvtEntry * entry, bool isFirstCall);
s32 func_800eb5dc(EvtEntry * entry, bool isFirstCall);
s32 func_800eb654(EvtEntry * entry, bool isFirstCall);
s32 evt_hitobj_attr_onoff(EvtEntry * entry, bool isFirstCall);
s32 func_800eb7f4(EvtEntry * entry, bool isFirstCall);
s32 func_800eb8bc(const char * name, HitObj * hit);
s32 func_800ebd74(EvtEntry * entry, bool isFirstCall);

#define HIT_S16(h, off) (*(s16 *) ((u8 *) (h) + (off)))

s32 func_800eab1c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    func_8006f7cc(id, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_800eabb8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    func_8006f884(id, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_hitobj_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 group = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    if (group == 0)
    {
        if (on != 0)
        {
            hitObjFlagOff(false, name, 1);
        }
        else
        {
            hitObjFlagOn(false, name, 1);
        }
    }
    else
    {
        if (on != 0)
        {
            hitGrpFlagOff(false, name, 1);
        }
        else
        {
            hitGrpFlagOn(false, name, 1);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ead20(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 group = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    if (group == 0)
    {
        if (on != 0)
        {
            hitObjFlagOff(true, name, 1);
        }
        else
        {
            hitObjFlagOn(true, name, 1);
        }
    }
    else
    {
        if (on != 0)
        {
            hitGrpFlagOff(true, name, 1);
        }
        else
        {
            hitGrpFlagOn(true, name, 1);
        }
    }
    return EVT_RET_CONTINUE;
}

typedef struct
{
    u8 unk0[0x1c4];
    s32 unk1c4;
    u8 unk1c8[0x1d8 - 0x1c8];
    HitObj * unk1d8;
    u8 unk1dc[0x3ec - 0x1dc];
    HitObj * unk3ec[24];
    s32 unk44c;
} MarioHitView;

s32 func_800eadec(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    u32 attr = (u32) evtGetValue(entry, args[0]);
    MarioHitView * mp = (MarioHitView *) marioGetPtr();
    if (mp->unk1c4 != 0)
    {
        for (s32 i = 0; i < mp->unk44c; i++)
        {
            HitObj * hit = mp->unk3ec[i];
            if (hit != NULL && (attr & hitGetAttr(hit)))
            {
                evtSetValue(entry, args[1], 1);
                return EVT_RET_CONTINUE;
            }
        }
    }
    else
    {
        HitObj * hit = mp->unk1d8;
        if (hit != NULL && (attr & hitGetAttr(hit)))
        {
            evtSetValue(entry, args[1], 1);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(entry, args[1], 0);
    return EVT_RET_CONTINUE;
}

void func_800eaed0(HitObj * hit, s32 val)
{
    if (hit == NULL)
    {
        return;
    }
    HIT_S16(hit, 0xe2) = (s16) val;
    if (hit->child != NULL)
    {
        func_800eaed0(hit->child, val);
    }
    if (hit->nextSibling != NULL)
    {
        func_800eaed0(hit->nextSibling, val);
    }
}

s32 func_800eb15c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 group = evtGetValue(entry, args[1]);
    s32 val = evtGetValue(entry, args[2]);
    if (group == 0)
    {
        HitObj * hit = hitNameToPtr(name);
        if (hit != NULL)
        {
            HIT_S16(hit, 0xe2) = (s16) val;
        }
    }
    else
    {
        HitObj * hit = hitNameToPtr(name);
        if (hit != NULL)
        {
            HIT_S16(hit, 0xe2) = (s16) val;
            if (hit->child != NULL)
            {
                func_800eaed0(hit->child, val);
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_hit_bind_mapobj(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * hit_name = (const char *) evtGetValue(entry, args[0]);
    const char * map_name = (const char *) evtGetValue(entry, args[1]);
    if (hit_name == NULL)
    {
        __assert2("evt_hit.c", 0xe4, "hit_name",
                  "\x82\xbb\x82\xf1\x82\xc8\x96\xbc\x91O\x82\xcc\x83I\x83u\x83W\x83\x46\x82\xcd\x82\xc8\x82\xa2");
    }
    if (map_name == NULL)
    {
        __assert2("evt_hit.c", 0xe5, "map_name",
                  "\x82\xbb\x82\xf1\x82\xc8\x96\xbc\x91O\x82\xcc\x83I\x83u\x83W\x83\x46\x82\xcd\x82\xc8\x82\xa2");
    }
    hitBindMapObj(hit_name, map_name);
    return EVT_RET_CONTINUE;
}

s32 evt_hit_bind_update(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * hit_name = (const char *) evtGetValue(entry, args[0]);
    if (hit_name == NULL)
    {
        __assert2("evt_hit.c", 0xf4, "hit_name",
                  "\x82\xbb\x82\xf1\x82\xc8\x96\xbc\x91O\x82\xcc\x83I\x83u\x83W\x83\x46\x82\xcd\x82\xc8\x82\xa2");
    }
    hitBindUpdate(hit_name);
    return EVT_RET_CONTINUE;
}

s32 func_800eb564(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    Vec3 pos;
    hitObjGetPos(name, &pos);
    evtSetFloat(entry, args[1], pos.x);
    evtSetFloat(entry, args[2], pos.y);
    evtSetFloat(entry, args[3], pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_800eb5dc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    Vec3 normal;
    hitObjGetNormal(name, &normal);
    evtSetFloat(entry, args[1], normal.x);
    evtSetFloat(entry, args[2], normal.y);
    evtSetFloat(entry, args[3], normal.z);
    return EVT_RET_CONTINUE;
}

s32 func_800eb654(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    u32 mask = (u32) args[3];
    if (group == 0)
    {
        if (on == 0)
        {
            hitObjFlagOff(false, name, (u16) mask);
        }
        else
        {
            hitObjFlagOn(false, name, (u16) mask);
        }
    }
    else
    {
        if (on == 0)
        {
            hitGrpFlagOff(false, name, (u16) mask);
        }
        else
        {
            hitGrpFlagOn(false, name, (u16) mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_hitobj_attr_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    u32 mask = (u32) args[3];
    if (group == 0)
    {
        if (on == 0)
        {
            hitObjAttrOff(false, name, mask);
        }
        else
        {
            hitObjAttrOn(false, name, mask);
        }
    }
    else
    {
        if (on == 0)
        {
            hitGrpAttrOff(false, name, mask);
        }
        else
        {
            hitGrpAttrOn(false, name, mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eb7f4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    u32 mask = (u32) args[3];
    if (group == 0)
    {
        if (on == 0)
        {
            hitObjAttrOff(true, name, mask);
        }
        else
        {
            hitObjAttrOn(true, name, mask);
        }
    }
    else
    {
        if (on == 0)
        {
            hitGrpAttrOff(true, name, mask);
        }
        else
        {
            hitGrpAttrOn(true, name, mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eb8bc(const char * name, HitObj * hit)
{
    if (strcmp(hit->joint->name, name) == 0)
    {
        return 1;
    }
    if (hit->child != NULL)
    {
        return func_800eb8bc(name, hit->child);
    }
    if (hit->nextSibling != NULL)
    {
        return func_800eb8bc(name, hit->nextSibling);
    }
    return 0;
}

s32 func_800ebd74(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    const char * grpName = (const char *) evtGetValue(entry, args[1]);
    HitObj * hit = hitNameToPtr(grpName);
    if (name == NULL)
    {
        evtSetValue(entry, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    if (strcmp(hit->joint->name, name) == 0)
    {
        evtSetValue(entry, args[2], 1);
        return EVT_RET_CONTINUE;
    }
    if (hit->child == NULL)
    {
        evtSetValue(entry, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, args[2], func_800eb8bc(name, hit->child));
    return EVT_RET_CONTINUE;
}

}
