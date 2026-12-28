#include <common.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(x)
#include <spm/evt_door.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(x) void x();
#define PSMTXConcat _hdr_PSMTXConcat
#define PSMTXMultVec _hdr_PSMTXMultVec
#define PSMTXRotRad _hdr_PSMTXRotRad
#define PSMTXTrans _hdr_PSMTXTrans
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSMTXMultVec
#undef PSMTXRotRad
#undef PSMTXTrans
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <spm/hitdrv.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/itemdrv.h>
#include <spm/map_data.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/mario_pouch.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {
extern EvtDoorWork * lbl_805ae020;
void evtDoorInit(void);
s32 evt_door_flag_onoff(EvtEntry * entry, bool firstRun);
s32 func_800e1040(void);
s32 func_800e1058(void);
s32 func_800e1070(void);
bool evtDoorCheckMapDoorDescExists(const char * name);
bool evtDoorCheckMapDoorDescInUnkMask(const char * name);
s32 func_800e11d0(void);
void func_800e120c(EvtEntry * entry, DoorDesc * desc, Vec3 * pos1, Vec3 * pos2);
s32 evt_door_cmd(EvtEntry * entry, bool firstRun);
s32 func_800e186c(EvtEntry * entry, bool firstRun);
s32 func_800e18d0(EvtEntry * entry, bool firstRun);
s32 func_800e1934(EvtEntry * entry, bool firstRun);
s32 func_800e1c6c(EvtEntry * entry, bool firstRun);
s32 func_800e1d34(EvtEntry * entry, bool firstRun);
s32 func_800e1e38(EvtEntry * entry, bool firstRun);
s32 func_800e1f34(EvtEntry * entry, bool firstRun);
s32 func_800e200c(EvtEntry * entry, bool firstRun);
s32 evt_door_set_active_door_desc(EvtEntry * entry, bool firstRun);
s32 func_800e21d0(void);
s32 func_800e21d8(void);
s32 func_800e21e0(EvtEntry * entry, bool firstRun);
s32 evt_door_get_desc(EvtEntry * entry, bool firstRun);
void func_800e2500(DoorDesc * desc);
void roomBottomlesssCb(void);
s32 func_800e2b78(EvtEntry * entry, bool firstRun);
s32 func_800e3050(EvtEntry * entry, bool firstRun);
s32 func_800e32a0(EvtEntry * entry, bool firstRun);
s32 func_800e333c(EvtEntry * entry, bool firstRun);
s32 func_800e34f0(EvtEntry * entry, bool firstRun);
s32 func_800e3ad4(EvtEntry * entry, bool firstRun);
s32 func_800e3b08(EvtEntry * entry, bool firstRun);
s32 func_800e3b60(EvtEntry * entry, bool firstRun);
s32 func_800e3ef4(EvtEntry * entry, bool firstRun);
s32 func_800e3f74(EvtEntry * entry, bool firstRun);
s32 func_800e4014(EvtEntry * entry, bool firstRun);
s32 func_800e40e0(void);
s32 evt_door_add_map_door_desc_to_unk_mask(EvtEntry * entry, bool firstRun);
s32 func_800e45c8(EvtEntry * entry, bool firstRun);
s32 func_800e468c(EvtEntry * entry, bool firstRun);
s32 evt_door_get_map_door_desc(EvtEntry * entry, bool firstRun);
s32 func_800e47a8(EvtEntry * entry, bool firstRun);
s32 func_800e56b4(EvtEntry * entry, bool firstRun);
DokanDesc * evt_door_get_dokan_descs(void);
s32 evt_door_get_dokan_desc_num(void);
MapDoorDesc * evt_door_get_map_door_descs(void);
s32 evt_door_get_map_door_desc_num(void);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXMultVec(const Mtx34 m, const Vec3 * src, Vec3 * dst);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXTrans(Mtx34 m, f32 xT, f32 yT, f32 zT);

s32 func_800e0d78(u32 flags, s32 type, const char * hitName, s32 param_4, EvtScriptCode * script, void * desc);
void func_800533cc(s32, Vec3 *, Vec3 *, Vec3 *);
f32 func_801317a0(void);
f32 func_801318f8(void);
void func_80176880(void);
s32 func_801768b4(void);

extern u8 lbl_80411060[];
extern u8 lbl_80411fc8[];
extern const char * lbl_80412ce8[];
extern u8 jumptable_804107E8[];
extern u8 lbl_80412D18[];
extern u32 lbl_80415cf0[48];
extern u32 lbl_80415db0[21];
extern u8 lbl_80415e04[];
extern u8 lbl_80417598[];
}

typedef struct
{
    /* 0x000 */ u16 flags;
    /* 0x004 */ DoorDesc * doorDescs;
    /* 0x008 */ s32 doorDescNum;
    /* 0x00C */ s32 doorCaseIds[16][6];
    /* 0x18C */ s32 savedMapObjFlags;
    /* 0x190 */ u32 doorActiveMask;
    /* 0x194 */ NPCEntry * savedNpcs[80];
    /* 0x2D4 */ s32 unk2d4;
    /* 0x2D8 */ DoorDesc * activeDoorDesc;
    /* 0x2DC */ DokanDesc * dokanDescs;
    /* 0x2E0 */ s32 dokanDescNum;
    /* 0x2E4 */ s32 dokanCaseIds2d[16];
    /* 0x324 */ s32 dokanCaseIds3d[16];
    /* 0x364 */ u32 dokanActiveMask;
    /* 0x368 */ s32 unk368;
    /* 0x36C */ MapDoorDesc * mapDoorDescs;
    /* 0x370 */ s32 mapDoorDescNum;
    /* 0x374 */ EvtScriptCode * mapDoorEvents[32][2];
    /* 0x474 */ u32 mapDoorActiveMask;
    /* 0x478 */ u32 mapDoorUnkMask;
    /* 0x47C */ s32 mapDoorCaseIds2d[32];
    /* 0x4FC */ s32 mapDoorCaseIds3d[32];
} EvtDoorWorkFull;

#define wp ((EvtDoorWorkFull *)lbl_805ae020)

void evtDoorInit()
{
    memset(wp, 0, sizeof(EvtDoorWorkFull));
}

s32 evt_door_flag_onoff(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    s32 cmd = *args;
    if (cmd == 0)
    {
        wp->flags &= ~args[1];
    }
    else if (cmd == 1)
    {
        wp->flags |= args[1];
    }
    else if (cmd == 2)
    {
        evtSetValue(entry, args[1], wp->flags);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e1040()
{
    return wp->flags & ~0x8c30;
}

s32 func_800e1058()
{
    return wp->flags & ~0x8030;
}

s32 func_800e1070()
{
    return (wp->flags >> 5) & 1;
}

bool evtDoorCheckMapDoorDescExists(const char * name)
{
    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        return false;
    return (wp->mapDoorActiveMask & (1U << i)) != 0;
}

bool evtDoorCheckMapDoorDescInUnkMask(const char * name)
{
    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        return false;
    return (wp->mapDoorUnkMask & (1U << i)) != 0;
}

DoorDesc * evtDoorGetActiveDoorDesc()
{
    if (wp->flags & 0x800)
        return wp->activeDoorDesc;
    return NULL;
}

s32 func_800e11d0()
{
    return (wp->flags >> 10) & 1;
}

s32 evt_door_wait_flag(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    s32 flag = entry->pCurData[0];
    if (wp->flags & flag)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

void func_800e120c(EvtEntry * entry, DoorDesc * desc, Vec3 * pos1, Vec3 * pos2)
{
    (void)entry;
    s32 type = desc->type;
    const char * hit1 = desc->closeCase1Name;
    const char * hit2 = desc->openCase1Name;
    ((MapObj * (*)(const char *))mapGetMapObj)(desc->name);

    f32 d1 = 40.0f;
    f32 d2 = 40.0f;
    f32 d3 = 30.0f;
    if (desc->flags & 2)
    {
        d2 = 10.0f;
        d1 = 5.0f;
        d3 = 10.0f;
    }

    Vec3 pos, nrm;
    switch (type)
    {
        case 0:
        case 1:
        {
            if (hit2 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit2, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit2, &nrm);
                pos2->x = (nrm.x * d2 + pos.x) - nrm.z * d1;
                pos2->y = marioGetPtr()->position.y;
                pos2->z = (nrm.z * d2 + pos.z) + nrm.x * d1;
            }
            else
            {
                *pos2 = marioGetPtr()->position;
            }
            if (hit1 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit1, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit1, &nrm);
                pos1->x = nrm.x * d3 + pos.x;
                pos1->y = marioGetPtr()->position.y;
                pos1->z = nrm.z * d3 + pos.z;
            }
            else
            {
                *pos1 = marioGetPtr()->position;
            }
            break;
        }
        case 2:
        {
            if (hit2 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit2, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit2, &nrm);
                pos2->x = (nrm.x * d2 + pos.x) + nrm.z * d1;
                pos2->y = marioGetPtr()->position.y;
                pos2->z = (nrm.z * d2 + pos.z) - nrm.x * d1;
            }
            else
            {
                *pos2 = marioGetPtr()->position;
            }
            if (hit1 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit1, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit1, &nrm);
                pos1->x = nrm.x * d3 + pos.x;
                pos1->y = marioGetPtr()->position.y;
                pos1->z = nrm.z * d3 + pos.z;
            }
            else
            {
                *pos1 = marioGetPtr()->position;
            }
            break;
        }
        case 3:
        {
            if (hit2 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit2, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit2, &nrm);
                pos2->x = nrm.x * d2 + pos.x;
                pos2->y = marioGetPtr()->position.y;
                pos2->z = nrm.z * d2 + pos.z;
            }
            else
            {
                *pos2 = marioGetPtr()->position;
            }
            if (hit1 != NULL)
            {
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(hit1, &pos);
                ((void (*)(const char *, Vec3 *))hitObjGetNormal)(hit1, &nrm);
                pos1->x = nrm.x * d2 + pos.x;
                pos1->y = marioGetPtr()->position.y;
                pos1->z = nrm.z * d2 + pos.z;
            }
            else
            {
                *pos1 = marioGetPtr()->position;
            }
            break;
        }
    }
}

s32 evt_door_cmd(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 cmd = evtGetValue(entry, args[1]);
    Vec3 v1 = {0.0f, 0.0f, 0.0f};
    Vec3 v2 = {0.0f, 0.0f, 0.0f};

    switch (cmd)
    {
        case 0:
            evtSetValue(entry, args[2], desc->type);
            break;
        case 1:
            evtSetValue(entry, args[2], (s32)desc->name);
            evtSetValue(entry, args[3], (s32)desc->closeCase1Name);
            evtSetValue(entry, args[4], (s32)desc->openCase1Name);
            evtSetValue(entry, args[5], (s32)desc->closeCase2Name);
            evtSetValue(entry, args[6], (s32)desc->openCase2Name);
            break;
        case 2:
            evtSetValue(entry, args[2], (s32)desc->field8_0x20);
            evtSetValue(entry, args[3], (s32)desc->field9_0x24);
            evtSetValue(entry, args[4], (s32)desc->field10_0x28);
            break;
        case 3:
            evtSetValue(entry, args[2], (s32)desc->mapGrpName);
            evtSetValue(entry, args[3], (s32)desc->hitGrpName1);
            evtSetValue(entry, args[4], (s32)desc->hitGrpName2);
            break;
        case 4:
            func_800e120c(entry, desc, &v1, &v2);
            evtSetValue(entry, args[2], (s32)v1.x);
            evtSetValue(entry, args[3], (s32)v1.y);
            evtSetValue(entry, args[4], (s32)v1.z);
            break;
        case 5:
            func_800e120c(entry, desc, &v1, &v2);
            evtSetValue(entry, args[2], (s32)v2.x);
            evtSetValue(entry, args[3], (s32)v2.y);
            evtSetValue(entry, args[4], (s32)v2.z);
            break;
        case 6:
            evtSetValue(entry, args[2], (s32)desc->interactScript);
            break;
        case 7:
            evtSetValue(entry, args[2], (s32)desc->initScript);
            evtSetValue(entry, args[3], (s32)desc->moveScript);
            break;
        case 8:
            evtSetValue(entry, args[2], desc->field2_0x8);
            break;
        case 9:
            evtSetValue(entry, args[2], (s32)desc->flags);
            break;
        case 10:
            evtSetValue(entry, args[2], (s32)desc->field14_0x38);
            evtSetValue(entry, args[3], (s32)desc->field15_0x3c);
            break;
        case 11:
            wp->unk2d4 = evtGetValue(entry, args[2]);
            break;
        case 12:
            evtSetValue(entry, args[2], wp->unk2d4);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e186c(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    MapObj * obj = ((MapObj * (*)(const char *))mapGetMapObj)(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    wp->savedMapObjFlags = *(s32 *)obj;
    return EVT_RET_CONTINUE;
}

s32 func_800e18d0(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    MapObj * obj = ((MapObj * (*)(const char *))mapGetMapObj)(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    *(s32 *)obj = wp->savedMapObjFlags;
    return EVT_RET_CONTINUE;
}

s32 func_800e1934(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 hide = evtGetValue(entry, args[1]);
    MarioWork * mp;
    s32 i;
    marioGetPtr();
    const char ** npcList = desc->npcNameList;
    const char ** mobjList = desc->mobjNameList;
    const char ** itemList = desc->itemNameList;

    if (hide != 0)
    {
        mp = marioGetPtr();
        if (mp != NULL)
        {
            for (i = 0; i < 5; i++)
            {
                s32 id = *(s32 *)((u8 *)mp + i * 4 + 0x24c);
                if (id != -1)
                    ((void (*)(s32, s32))animPoseSetFlagF0On)(id, 0x20000000);
            }
        }
        GuideWork * gw = guideGetWork();
        if (gw != NULL)
            ((void (*)(s32, s32))animPoseSetFlagF0On)(*(s32 *)((u8 *)gw + 8), 0x20000000);
        FairyEntry * fairies = fairyGetEntries();
        s32 nFairies = fairyGetNum();
        {
            FairyEntry * fp = fairies;
            for (i = 0; i < nFairies; i++, fp++)
            {
                s32 id = *(s32 *)((u8 *)fp + 0xc);
                if (id != -1)
                    ((void (*)(s32, s32))animPoseSetFlagF0On)(id, 0x20000000);
            }
        }
        if (npcList != NULL)
        {
            while (*npcList != NULL)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcList);
                if (npc != NULL)
                {
                    s32 id = *(s32 *)&npc->m_Anim;
                    NPCPart * part = npc->parts;
                    if (id != -1)
                        ((void (*)(s32, s32))animPoseSetFlagF0On)(id, 0x20000000);
                    while (part != NULL)
                    {
                        part->flag2c &= ~1;
                        if (*(s32 *)((u8 *)part + 0x54) != -1)
                            ((void (*)(s32, s32))animPoseSetFlagF0On)(*(s32 *)((u8 *)part + 0x54), 0x20000000);
                        part = part->nextPart;
                    }
                }
                npcList++;
            }
        }
        if (mobjList != NULL)
        {
            while (*mobjList != NULL)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjList);
                if (mobj != NULL)
                    ((void (*)(s32, s32))animPoseSetFlagF0On)(*(s32 *)((u8 *)mobj + 0x48), 0x20000000);
                mobjList++;
            }
        }
        if (itemList != NULL)
        {
            while (*itemList != NULL)
            {
                ItemEntry * item = itemNameToPtr(*itemList);
                if (item != NULL)
                    iconFlagOn(item->name, 0x40);
                itemList++;
            }
        }
    }
    else
    {
        mp = marioGetPtr();
        if (mp != NULL)
        {
            for (i = 0; i < 5; i++)
            {
                s32 id = *(s32 *)((u8 *)mp + i * 4 + 0x24c);
                if (id != -1)
                    ((void (*)(s32, s32))animPoseSetFlagF0Off)(id, 0x20000000);
            }
        }
        GuideWork * gw = guideGetWork();
        if (gw != NULL)
            ((void (*)(s32, s32))animPoseSetFlagF0Off)(*(s32 *)((u8 *)gw + 8), 0x20000000);
        FairyEntry * fairies = fairyGetEntries();
        s32 nFairies = fairyGetNum();
        {
            FairyEntry * fp = fairies;
            for (i = 0; i < nFairies; i++, fp++)
            {
                s32 id = *(s32 *)((u8 *)fp + 0xc);
                if (id != -1)
                    ((void (*)(s32, s32))animPoseSetFlagF0Off)(id, 0x20000000);
            }
        }
        if (npcList != NULL)
        {
            while (*npcList != NULL)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcList);
                if (npc != NULL)
                {
                    s32 id = *(s32 *)&npc->m_Anim;
                    NPCPart * part = npc->parts;
                    if (id != -1)
                        ((void (*)(s32, s32))animPoseSetFlagF0Off)(id, 0x20000000);
                    while (part != NULL)
                    {
                        part->flag2c |= 1;
                        if (*(s32 *)((u8 *)part + 0x54) != -1)
                            ((void (*)(s32, s32))animPoseSetFlagF0Off)(*(s32 *)((u8 *)part + 0x54), 0x20000000);
                        part = part->nextPart;
                    }
                }
                npcList++;
            }
        }
        if (mobjList != NULL)
        {
            while (*mobjList != NULL)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjList);
                if (mobj != NULL)
                    ((void (*)(s32, s32))animPoseSetFlagF0Off)(*(s32 *)((u8 *)mobj + 0x48), 0x20000000);
                mobjList++;
            }
        }
        if (itemList != NULL)
        {
            while (*itemList != NULL)
            {
                ItemEntry * item = itemNameToPtr(*itemList);
                if (item != NULL)
                    iconFlagOff(item->name, 0x40);
                itemList++;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e1c6c(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    const char ** npcList = desc->npcNameList;
    if (val != 0)
    {
        if (npcList != NULL)
        {
            while (*npcList != NULL)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcList);
                if (npc != NULL)
                    npc->flag8 &= ~0x40000000;
                npcList++;
            }
        }
    }
    else
    {
        if (npcList != NULL)
        {
            while (*npcList != NULL)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcList);
                if (npc != NULL)
                    npc->flag8 |= 0x40000000;
                npcList++;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e1d34(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    const char ** p;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, entry->pCurData[0]);
    const char ** npcList = desc->npcNameList;
    s32 i;
    NPCWork * npcWp = npcGetWorkPtr();
    NPCEntry * npcs = npcWp->entries;
    memset(wp->savedNpcs, 0, sizeof(wp->savedNpcs));
    s32 savedIdx = 0;
    for (i = 0; i < npcWp->num; i++, npcs++)
    {
        if ((npcs->flag8 & 1) && (npcs->flag8 & 0x400000) && !(npcs->flag8 & 0x40000000))
        {
            if (npcList != NULL)
            {
                p = npcList;
                s32 found = 0;
                while (*p != NULL)
                {
                    NPCEntry * npc = npcNameToPtr_NoAssert(*p);
                    if (npc != NULL && strcmp(npcs->name, npc->name) == 0)
                        found = 1;
                    p++;
                }
                if (found)
                    continue;
            }
            npcs->flag8 |= 0x40000000;
            wp->savedNpcs[savedIdx++] = npcs;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e1e38(EvtEntry * entry, bool firstRun)
{
    (void)entry;
    (void)firstRun;
    for (s32 i = 0; i < 80; i++)
    {
        NPCEntry * npc = wp->savedNpcs[i];
        if (npc != NULL && (npc->flag8 & 1))
            npc->flag8 &= ~0x40000000;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e1f34(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    const char ** mobjList = desc->mobjNameList;
    if (val != 0)
    {
        if (mobjList != NULL)
        {
            while (*mobjList != NULL)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjList);
                if (mobj != NULL)
                {
                    mobj->flag0 &= ~0x4000;
                    ((void (*)(const char *))mobjHitOn)(mobj->instanceName);
                }
                mobjList++;
            }
        }
    }
    else
    {
        if (mobjList != NULL)
        {
            while (*mobjList != NULL)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjList);
                if (mobj != NULL)
                {
                    mobj->flag0 |= 0x4000;
                    ((void (*)(const char *))mobjHitOff)(mobj->instanceName);
                }
                mobjList++;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e200c(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    const char ** itemList = desc->itemNameList;
    if (val != 0)
    {
        if (itemList != NULL)
        {
            while (*itemList != NULL)
            {
                ItemEntry * item = itemNameToPtr(*itemList);
                if (item != NULL)
                    item->flags &= ~0x802;
                itemList++;
            }
        }
    }
    else
    {
        if (itemList != NULL)
        {
            while (*itemList != NULL)
            {
                ItemEntry * item = itemNameToPtr(*itemList);
                if (item != NULL)
                    item->flags |= 0x802;
                itemList++;
            }
        }
        ItemWork * iwp = itemGetWork();
        s32 i;
        s32 j;
        ItemEntry * items = iwp->entries;
        for (i = 0; i < iwp->num; i++, items++)
        {
            if (items->flags & 1)
            {
                DoorDesc * d = wp->doorDescs;
                s32 found = 0;
                for (j = 0; j < wp->doorDescNum; j++, d++)
                {
                    const char ** p = d->itemNameList;
                    if (p != NULL)
                    {
                        while (*p != NULL)
                        {
                            ItemEntry * item = itemNameToPtr(*p);
                            if (item != NULL && strcmp(items->name, item->name) == 0)
                            {
                                found = 1;
                                break;
                            }
                            p++;
                        }
                    }
                }
                if (!found)
                {
                    u32 flags = *(u32 *)((u8 *)items + 0x24);
                    // Wait: 0x24(r28) is pointer? Look at lines 2183-2185:
                    // lwz r3, 0x24(r28); lwz r0, 0x0(r3); rlwinm. r0, r0, 0, 24, 25
                    if (*(u32 *)items->icon & 0xc0)
                        itemDelete(items->name);
                }
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_door_set_active_door_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    wp->activeDoorDesc = (DoorDesc *)evtGetValue(entry, entry->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800e21d0()
{
    return EVT_RET_CONTINUE;
}

s32 func_800e21d8()
{
    return EVT_RET_CONTINUE;
}

s32 func_800e21e0(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * desc = (DoorDesc *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    CamEntry * cam = camGetPtr(marioGetPtr()->camId);

    Mtx34 m1, m2, mRot;
    PSMTXTrans(m1, x, y, z);
    PSMTXTrans(m2, -x, -y, -z);
    if (desc->flags & 1)
        PSMTXRotRad(mRot, 'y', 1.5707964f);
    else
        PSMTXRotRad(mRot, 'y', -1.5707964f);

    PSMTXConcat(m1, mRot, m1);
    PSMTXConcat(m1, m2, m1);

    Vec3 v1, v2;
    PSMTXMultVec(m1, &cam->target, &v1);
    PSMTXMultVec(m1, &cam->pos, &v2);

    Vec3 c2, c1, base;
    base.x = x;
    base.y = y;
    base.z = z;
    func_800533cc(0, &base, &c1, &c2);

    f32 t = (desc->flags & 2) ? 1.0f : 0.5f;
    v2.x = v2.x * (1.0f - t) + c1.x * t;
    v2.y = v2.y * (1.0f - t) + c1.y * t;
    v2.z = v2.z * (1.0f - t) + c1.z * t;
    v1.x = v1.x * (1.0f - t) + c2.x * t;
    v1.y = v1.y * (1.0f - t) + c2.y * t;
    v1.z = v1.z * (1.0f - t) + c2.z * t;

    evtSetFloat(entry, args[4], v2.x);
    evtSetFloat(entry, args[5], v2.y);
    evtSetFloat(entry, args[6], v2.z);
    evtSetFloat(entry, args[7], v1.x);
    evtSetFloat(entry, args[8], v1.y);
    evtSetFloat(entry, args[9], v1.z);
    return EVT_RET_CONTINUE;
}

s32 evt_door_get_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    DoorDesc * desc = wp->doorDescs;
    s32 i;
    for (i = 0; i < wp->doorDescNum; i++, desc++)
    {
        if (strcmp(desc->name, name) == 0)
            break;
    }
    if (i >= wp->doorDescNum)
        __assert2("evt_door.c", 0x46a, "i < wp->door_desc_num", "そんな名前のドアはない %s\n", name);
    evtSetValue(entry, args[1], (s32)desc);
    return EVT_RET_CONTINUE;
}

void func_800e2500(DoorDesc * desc)
{
    MarioWork * mp = marioGetPtr();
    const char * mapName = gp->mapName;
    if (strcmp(mapName, "mac_09") == 0 && strcmp(desc->name, "ie_02_doa") == 0 && mp->position.z > 1810.0f && mp->position.z < 1960.0f)
        return;
    if (strcmp(mapName, "mac_19") == 0 && strcmp(desc->name, "ie_12_doa") == 0 && mp->position.z > -1940.0f && mp->position.z < -1810.0f)
        return;
    Vec3 pos;
    ((void (*)(const char *, Vec3 *))hitObjGetPos)(desc->closeCase1Name, &pos);
    mp->position.x = pos.x;
    *(f32 *)((u8 *)mp + 0xe0) = pos.x;
    *(f32 *)((u8 *)mp + 0xec) = pos.x;
}

void roomBottomlesssCb()
{
}

s32 evt_door_set_door_descs(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    DoorDesc * descs = (DoorDesc *)evtGetValue(entry, args[0]);
    s32 n = evtGetValue(entry, args[1]);
    if (n >= 16)
        __assert2("evt_door.c", 0x798, "n < DOOR_MAX", "登録できません");
    wp->flags &= ~1;
    wp->doorDescs = descs;
    wp->doorDescNum = n;
    for (s32 i = 0; i < n; i++, descs++)
    {
        const char ** npcs;
        s32 j;
        u32 flags = 5;
        if (descs->flags & 2)
            flags |= 0x4000;
        void * cur[13];
        cur[0] = descs;
        if (descs->mapGrpName != NULL)
            mapGrpFlagOn(false, descs->mapGrpName, 1);
        if (descs->hitGrpName1 != NULL)
            hitGrpFlagOn(false, descs->hitGrpName1, 1);
        if (descs->hitGrpName2 != NULL)
            hitGrpFlagOn(false, descs->hitGrpName2, 1);
        npcs = descs->npcNameList;
        if (npcs != NULL)
        {
            while (*npcs != NULL)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcs);
                if (npc != NULL)
                {
                    npc->flag8 |= 0x40000000;
                    npc->flagC |= 0x1000000;
                    ((void (*)(NPCEntry *))npcFinishFlipInstant)(npc);
                    ((void (*)(NPCEntry *))func_801ca2d8)(npc);
                }
                npcs++;
            }
        }
        const char ** mobjs = descs->mobjNameList;
        if (mobjs != NULL)
        {
            while (*mobjs != NULL)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjs);
                if (mobj != NULL)
                {
                    mobj->flag0 |= 0x4000;
                    ((void (*)(const char *))mobjHitOff)(mobj->instanceName);
                }
                mobjs++;
            }
        }
        const char ** items = descs->itemNameList;
        if (items != NULL)
        {
            while (*items != NULL)
            {
                ItemEntry * item = itemNameToPtr(*items);
                if (item != NULL)
                    item->flags |= 0x802;
                items++;
            }
        }
        j = 0;
        if (descs->closeCase1Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, descs->closeCase1Name, 0, (EvtScriptCode *)lbl_80411fc8, cur);
            j++;
        }
        if (descs->openCase1Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, descs->openCase1Name, 0, (EvtScriptCode *)lbl_80411060, cur);
            j++;
        }
        if (descs->closeCase2Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, descs->closeCase2Name, 0, (EvtScriptCode *)lbl_80411fc8, cur);
            j++;
        }
        if (descs->openCase2Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, descs->openCase2Name, 0, (EvtScriptCode *)lbl_80411060, cur);
        }
        wp->doorActiveMask |= (1U << i);
    }
    animPoseEntry("OFF_house_01", 0);
    return EVT_RET_CONTINUE;
}

s32 evt_door_enable_disable_door_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    s32 i;
    EvtVar * args = entry->pCurData;
    s32 enable = evtGetValue(entry, args[0]);
    const char * name = (const char *)evtGetValue(entry, args[1]);
    for (i = 0; i < wp->doorDescNum; i++)
    {
        if (strcmp(wp->doorDescs[i].name, name) == 0)
            break;
    }
    if (i >= wp->doorDescNum)
        return EVT_RET_CONTINUE;

    if (enable != 0)
    {
        u32 mask = 1U << i;
        if (wp->doorActiveMask & mask)
            return EVT_RET_CONTINUE;
        void * cur[13];
        DoorDesc * desc = &wp->doorDescs[i];
        u32 flags = 5;
        if (desc->flags & 2)
            flags |= 0x4000;
        cur[0] = desc;
        s32 j = 0;
        if (desc->closeCase1Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, desc->closeCase1Name, 0, (EvtScriptCode *)lbl_80411fc8, cur);
            j++;
        }
        if (desc->openCase1Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, desc->openCase1Name, 0, (EvtScriptCode *)lbl_80411060, cur);
            j++;
        }
        if (desc->closeCase2Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, desc->closeCase2Name, 0, (EvtScriptCode *)lbl_80411fc8, cur);
            j++;
        }
        if (desc->openCase2Name != NULL)
        {
            wp->doorCaseIds[i][j] = func_800e0d78(flags, 1, desc->openCase2Name, 0, (EvtScriptCode *)lbl_80411060, cur);
        }
        wp->doorActiveMask |= mask;
    }
    else
    {
        u32 mask = 1U << i;
        if (!(wp->doorActiveMask & mask))
            return EVT_RET_CONTINUE;
        caseDelete(wp->doorCaseIds[i][0]);
        caseDelete(wp->doorCaseIds[i][1]);
        caseDelete(wp->doorCaseIds[i][2]);
        caseDelete(wp->doorCaseIds[i][3]);
        wp->doorActiveMask &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e2b78(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    s32 cmd = evtGetValue(entry, args[0]);
    DokanDesc * desc = (DokanDesc *)evtGetValue(entry, args[1]);
    switch (cmd)
    {
        case 0:
            evtSetValue(entry, args[2], desc->scriptNumber);
            break;
        case 1:
            evtSetValue(entry, args[2], (s32)desc->mapName);
            evtSetValue(entry, args[3], (s32)desc->hitName2d);
            evtSetValue(entry, args[4], (s32)desc->hitName3d);
            break;
        case 2:
            evtSetValue(entry, args[2], (s32)desc->destMapName);
            evtSetValue(entry, args[3], (s32)desc->destDoorName);
            break;
        case 3:
            evtSetValue(entry, args[2], (s32)desc->name);
            break;
        case 4:
        {
            s32 hit = 0;
            s32 i;
            for (i = 0; i < wp->dokanDescNum; i++)
            {
                if (strcmp(wp->dokanDescs[i].name, desc->destDoorName) == 0)
                    break;
            }
            if (i >= wp->dokanDescNum)
                __assert2("evt_door.c", 0x8a4, "i < wp->dokan_desc_num", "この名前のドカンがない [%s]", desc->destDoorName);

            Vec3 pos;
            ((void (*)(const char *, Vec3 *))hitObjGetPos)(wp->dokanDescs[i].hitName3d, &pos);
            f32 hitX, hitY, hitZ, dist, nx, ny, nz;
            s32 scriptNum = wp->dokanDescs[i].scriptNumber;
            if (scriptNum == 0)
            {
                dist = 0.0f;
                hit = hitCheckFilter(pos.x, 100.0f + pos.y, pos.z, 0.0f, -1.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
            }
            else if (scriptNum == 1)
            {
                dist = 0.0f;
                hit = hitCheckFilter(pos.x, pos.y - 100.0f, pos.z, 0.0f, 1.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                if (hit != 0)
                    hitY -= 5.0f + func_801318f8();
            }
            else if (scriptNum == 2)
            {
                dist = 0.0f;
                hit = hitCheckFilter(100.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                if (hit != 0)
                    hitX += func_801317a0() * 0.5f;
            }
            else if (scriptNum == 3)
            {
                if (wp->dokanDescs[i].flags & 0x800)
                {
                    dist = 0.0f;
                    hit = hitCheckFilter(100.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                    if (hit != 0)
                        hitX += func_801317a0() * 0.5f;
                }
                else
                {
                    dist = 0.0f;
                    hit = hitCheckFilter(pos.x - 100.0f, pos.y, pos.z, 1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                    if (hit != 0)
                        hitX -= func_801317a0() * 0.5f;
                }
            }
            if (hit != 0)
            {
                evtSetFloat(entry, args[2], hitX);
                evtSetFloat(entry, args[3], hitY);
                evtSetFloat(entry, args[4], hitZ);
            }
            else
            {
                evtSetFloat(entry, args[2], pos.x);
                evtSetFloat(entry, args[3], pos.y);
                evtSetFloat(entry, args[4], pos.z);
            }
            break;
        }
        case 5:
            evtSetValue(entry, args[2], desc->flags);
            break;
        case 6:
        {
            s32 i;
            for (i = 0; i < wp->dokanDescNum; i++)
            {
                if (strcmp(wp->dokanDescs[i].name, desc->destDoorName) == 0)
                    break;
            }
            if (i < wp->dokanDescNum)
                evtSetValue(entry, args[2], (s32)&wp->dokanDescs[i]);
            else
                evtSetValue(entry, args[2], 0);
            break;
        }
        case 7:
            evtSetValue(entry, args[2], wp->unk368);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e3050(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    DokanDesc * desc = (DokanDesc *)evtGetValue(entry, args[0]);
    s32 mode = evtGetValue(entry, args[1]);
    MarioWork * mp = marioGetPtr();
    if (firstRun)
    {
        entry->tempS[0] = 0;
        entry->tempS[1] = 0;
    }
    switch (entry->tempS[0])
    {
        case 0:
            if (animGroupBaseAsync(lbl_80412ce8[mp->character], 0, 0) != 0)
                entry->tempS[0]++;
            break;
        case 1:
        {
            if (mode == 1)
            {
                Vec3 pos;
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(desc->hitName3d, &pos);
                mp->position.x = pos.x;
                mp->position.z = pos.z;
            }
            else
            {
                Vec3 pos;
                ((void (*)(const char *, Vec3 *))hitObjGetPos)(desc->hitName3d, &pos);
                mp->position.z = pos.z;
            }
            marioPaperOn(lbl_80412ce8[mp->character]);
            switch (mode)
            {
                case 1:
                    marioChgPaper("enter_up");
                    break;
                case 0:
                    marioChgPaper("enter_down");
                    break;
                case 2:
                    marioChgPaper("enter_left");
                    break;
                case 3:
                    marioChgPaper("enter_left");
                    break;
            }
            if (mp->flags & 0x02000000)
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_FAR_DOKAN_PIECE_IN1", &mp->position);
            else
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_DOKAN_PIECE_IN1", &mp->position);
            if (mp->flags & 0x02000000)
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_FAR_DOKAN_IN1", &mp->position);
            else
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_DOKAN_IN1", &mp->position);
            entry->tempS[0]++;
            break;
        }
        case 2:
            if (animPoseGetLoopTimes(mp->animPoseIds[5]) < 1.0f)
                break;
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e32a0(EvtEntry * entry, bool firstRun)
{
    evtGetValue(entry, entry->pCurData[0]);
    MarioWork * mp = marioGetPtr();
    if (firstRun)
        entry->tempS[0] = 0;
    switch (entry->tempS[0])
    {
        case 0:
            if (animGroupBaseAsync(lbl_80412ce8[mp->character], 0, 0) != 0)
                return EVT_RET_CONTINUE;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e333c(EvtEntry * entry, bool firstRun)
{
    s32 scriptNum = ((DokanDesc *)evtGetValue(entry, entry->pCurData[0]))->scriptNumber;
    MarioWork * mp = marioGetPtr();
    if (firstRun)
        entry->tempS[0] = 0;
    switch (entry->tempS[0])
    {
        case 0:
            marioPaperOn(lbl_80412ce8[mp->character]);
            switch (scriptNum)
            {
                case 1:
                    marioChgPaper("out_up");
                    break;
                case 0:
                    marioChgPaper("out_down");
                    break;
                case 2:
                    marioChgPaper("out_right");
                    break;
                case 3:
                    marioChgPaper("out_right");
                    break;
            }
            if (mp->flags & 0x02000000)
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_FAR_DOKAN_OUT1", &mp->position);
            else
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_DOKAN_OUT1", &mp->position);
            if (mp->flags & 0x02000000)
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_FAR_DOKAN_PIECE_OUT1", &mp->position);
            else
                ((void (*)(const char *, Vec3 *))spsndSFXOn_3D)("SFX_MAP_DOKAN_PIECE_OUT1", &mp->position);
            entry->tempS[0]++;
            break;
        case 1:
            if (animPoseGetLoopTimes(mp->animPoseIds[5]) < 1.0f)
                break;
            marioPaperOff();
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e34f0(EvtEntry * entry, bool firstRun)
{
    (void)entry;
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 0x00100000))
        return EVT_RET_CONTINUE;
    if (firstRun)
    {
        mp->flags &= ~0x000f0000;
        mp->miscFlags &= ~1;
        ((void (*)(s32))marioChgMot2)(0x12);
        mp->flags |= 0x100;
        func_80176880();
    }
    if (func_801768b4() == 0)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_door_set_dokan_descs(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    u8 * dokanBase = jumptable_804107E8;
    DokanDesc * descs = (DokanDesc *)evtGetValue(entry, args[0]);
    s32 n = evtGetValue(entry, args[1]);
    if (n >= 16)
        __assert2("evt_door.c", 0xf93, "n < DOKAN_MAX", "登録できません");
    wp->flags &= ~2;
    wp->flags &= ~0x10;
    wp->dokanDescs = descs;
    wp->dokanDescNum = n;
    wp->unk368 = 0;

    for (s32 i = 0; i < n; i++, descs++)
    {
        if ((descs->flags & 1) || (descs->flags & 4))
            continue;
        void * cur[13];
        cur[0] = descs;
        u32 flags;
        EvtScriptCode * script;
        if (descs->mapName != NULL && descs->destMapName != NULL && strcmp(descs->mapName, descs->destMapName) != 0)
        {
            switch (descs->scriptNumber)
            {
                case 0:
                    script = (EvtScriptCode *)(dokanBase + 0x2530);
                    flags = 3;
                    break;
                case 2:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0xb20);
                    flags = 10;
                    break;
                case 3:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x10d8);
                    flags = 10;
                    break;
                default:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x7ac);
                    flags = 6;
                    break;
            }
        }
        else
        {
            switch (descs->scriptNumber)
            {
                case 0:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x1530);
                    flags = 3;
                    break;
                case 2:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x1c9c);
                    flags = 10;
                    break;
                case 3:
                    script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x2308);
                    flags = 10;
                    break;
                default:
                    __assert2("evt_door.c", 0xfd6, "0", "まだ対応していない");
                    break;
            }
        }
        if (descs->flags & 0x200)
            flags |= 0x4000;
        if (descs->flags & 0x10)
            flags |= 0x100;
        if (descs->flags & 0x20)
            flags |= 0x200;
        if (descs->flags & 0x40)
            flags |= 0x400;
        if (descs->hitName2d != NULL)
            wp->dokanCaseIds2d[i] = func_800e0d78(flags, 1, descs->hitName2d, 0, script, &cur);
        if (descs->hitName3d != NULL)
            wp->dokanCaseIds3d[i] = func_800e0d78(flags, 1, descs->hitName3d, 0, script, &cur);
        wp->dokanActiveMask |= (1U << i);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_door_enable_disable_dokan_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    u8 * dokanBase = jumptable_804107E8;
    s32 enable = evtGetValue(entry, args[0]);
    const char * name = (const char *)evtGetValue(entry, args[1]);
    s32 i;
    for (i = 0; i < wp->dokanDescNum; i++)
    {
        if (strcmp(wp->dokanDescs[i].name, name) == 0)
            break;
    }
    if (i >= wp->dokanDescNum)
        return EVT_RET_CONTINUE;

    if (enable != 0)
    {
        u32 mask = 1U << i;
        if (wp->dokanActiveMask & mask)
            return EVT_RET_CONTINUE;
        DokanDesc * desc = &wp->dokanDescs[i];
        if (!(desc->flags & 1))
        {
            void * cur[15];
            cur[0] = desc;
            u32 flags;
            EvtScriptCode * script;
            if (desc->mapName != NULL && desc->destMapName != NULL && strcmp(desc->mapName, desc->destMapName) != 0)
            {
                switch (desc->scriptNumber)
                {
                    case 0:
                        script = (EvtScriptCode *)(dokanBase + 0x2530);
                        flags = 3;
                        break;
                    case 2:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0xb20);
                        flags = 10;
                        break;
                    case 3:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x10d8);
                        flags = 10;
                        break;
                    default:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x7ac);
                        flags = 6;
                        break;
                }
            }
            else
            {
                switch (desc->scriptNumber)
                {
                    case 0:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x1530);
                        flags = 3;
                        break;
                    case 2:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x1c9c);
                        flags = 10;
                        break;
                    case 3:
                        script = (EvtScriptCode *)(dokanBase + 0x2530 + 0x2308);
                        flags = 10;
                        break;
                    default:
                        __assert2("evt_door.c", 0x1039, "0", "まだ対応していない");
                        break;
                }
            }
            if (desc->flags & 0x200)
                flags |= 0x4000;
            if (desc->flags & 0x10)
                flags |= 0x100;
            if (desc->flags & 0x20)
                flags |= 0x200;
            if (desc->flags & 0x40)
                flags |= 0x400;
            if (desc->hitName2d != NULL)
                wp->dokanCaseIds2d[0] = func_800e0d78(flags, 1, desc->hitName2d, 0, script, cur);
            if (desc->hitName3d != NULL)
                wp->dokanCaseIds3d[0] = func_800e0d78(flags, 1, desc->hitName3d, 0, script, cur);
        }
        wp->dokanActiveMask |= mask;
    }
    else
    {
        u32 mask = 1U << i;
        if (!(wp->dokanActiveMask & mask))
            return EVT_RET_CONTINUE;
        if (!(wp->dokanDescs[i].flags & 1))
        {
            caseDelete(wp->dokanCaseIds2d[i]);
            caseDelete(wp->dokanCaseIds3d[i]);
        }
        wp->dokanActiveMask &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e3ad4(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    wp->unk368 = evtGetValue(entry, entry->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800e3b08(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    if (evtGetValue(entry, entry->pCurData[0]) != 0)
        wp->flags |= 0x10;
    else
        wp->flags &= ~0x10;
    return EVT_RET_CONTINUE;
}

s32 func_800e3b60(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    MapDoorDesc * desc = (MapDoorDesc *)evtGetValue(entry, *args++);
    s32 cmd = evtGetValue(entry, *args++);
    MarioWork * mp = marioGetPtr();

    switch (cmd)
    {
        case 0:
            evtSetValue(entry, args[0], (s32)desc->flags);
            break;
        case 1:
            evtSetValue(entry, args[0], (s32)desc->name_l);
            evtSetValue(entry, args[1], (s32)desc->name_r);
            evtSetValue(entry, args[2], (s32)desc->hitName2d);
            evtSetValue(entry, args[3], (s32)desc->hitName3d);
            break;
        case 2:
            evtSetValue(entry, args[0], (s32)desc->destMapName);
            evtSetValue(entry, args[1], (s32)desc->destDoorName);
            break;
        case 3:
            evtSetValue(entry, args[0], (s32)desc->doorSfxIdx);
            break;
        case 4:
        {
            f32 angle = frand(6.2831855f);
            f32 rad = frand(40.0f);
            Vec3 off;
            off.x = rad * (f32)sin(angle);
            off.y = 15.0f + frand(20.0f);
            off.z = rad * (f32)cos(angle);
            switch (marioGetGravity())
            {
                case 0:
                    evtSetFloat(entry, *args++, mp->position.x + off.x);
                    evtSetFloat(entry, *args++, mp->position.y + off.y);
                    evtSetFloat(entry, *args++, mp->position.z + off.z);
                    break;
                case 1:
                    evtSetFloat(entry, *args++, mp->position.x + off.x);
                    evtSetFloat(entry, *args++, mp->position.y - off.y);
                    evtSetFloat(entry, *args++, mp->position.z + off.z);
                    break;
                case 2:
                    evtSetFloat(entry, *args++, mp->position.x + off.y);
                    evtSetFloat(entry, *args++, mp->position.y + off.x);
                    evtSetFloat(entry, *args++, mp->position.z + off.z);
                    break;
                case 3:
                    evtSetFloat(entry, *args++, mp->position.x - off.y);
                    evtSetFloat(entry, *args++, mp->position.y + off.x);
                    evtSetFloat(entry, *args++, mp->position.z + off.z);
                    break;
            }
        }
        case 5:
        {
            s32 i;
            for (i = 0; i < wp->mapDoorDescNum; i++)
            {
                if (strcmp(wp->mapDoorDescs[i].name_l, desc->name_l) == 0)
                    break;
            }
            if (i >= wp->mapDoorDescNum)
            {
                evtSetValue(entry, args[0], 0);
                return EVT_RET_CONTINUE;
            }
            s32 idx = evtGetValue(entry, args[0]);
            EvtScriptCode ** evts = wp->mapDoorEvents[i];
            evtSetValue(entry, args[1], (s32)evts[idx]);
            break;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e3ef4(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    if (val != 0)
    {
        void * p = ((void * (*)(s32, s32))func_8007706c)(val, 0);
        ((void (*)(s32, s32))animPoseSetFlagF0On)(*(s32 *)((u8 *)p + 0x104), 0x2000);
        GXColor col = {0x00, 0x00, 0x00, 0xff};
        ((void (*)(s32, GXColor *))animPoseSetMaterialEvtColor)(*(s32 *)((u8 *)p + 0x104), &col);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e3f74(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * mapName = gp->mapName;
    for (u32 i = 0; i < 24; i++)
    {
        if (strcmp(mapName, (const char *)lbl_80415cf0[i * 2]) == 0)
        {
            evtSetValue(entry, args[0], (s32)lbl_80415cf0[i * 2 + 1]);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(entry, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 func_800e4014(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    MapDoorDesc * desc = (MapDoorDesc *)evtGetValue(entry, LW(0));
    const char * doorName = desc->name_l;
    const char * mapName = gp->mapName;
    for (u32 i = 0; i < 7; i++)
    {
        if (strcmp(mapName, (const char *)lbl_80415db0[i * 3]) == 0 && strcmp(doorName, (const char *)lbl_80415db0[i * 3 + 1]) == 0)
        {
            evtSetValue(entry, args[0], (s32)lbl_80415db0[i * 3 + 2]);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(entry, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 func_800e40e0()
{
    SmartAllocation * p = smartAlloc(0x300000, 1);
    if (p != NULL)
        smartFree(p);
    return EVT_RET_CONTINUE;
}

s32 evt_door_set_map_door_descs(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    MapDoorDesc * descs = (MapDoorDesc *)evtGetValue(entry, args[0]);
    s32 n = evtGetValue(entry, args[1]);
    if (n >= 32)
        __assert2("evt_door.c", 0x14f6, "n < MAPDOOR_MAX", "登録できません");
    wp->flags &= ~4;
    wp->flags &= ~0x20;
    wp->mapDoorDescs = descs;
    wp->mapDoorDescNum = n;
    wp->mapDoorUnkMask = 0;
    for (s32 i = 0; i < n; i++, descs++)
    {
        void * cur[13];
        cur[0] = descs;
        u32 flags = 5;
        u8 * script = lbl_80415e04;
        if (descs->flags & 0x8000)
            flags |= 0x4000;
        if (descs->flags & 0x10)
            flags |= 0x100;
        if (descs->flags & 0x20)
            flags |= 0x200;
        if (descs->flags & 0x40)
            flags |= 0x400;
        if (descs->flags & 0x400)
            script = lbl_80417598;
        if (descs->hitName2d != NULL)
            wp->mapDoorCaseIds2d[i] = func_800e0d78(flags, 1, descs->hitName2d, 0, (EvtScriptCode *)script, cur);
        if (descs->hitName3d != NULL)
            wp->mapDoorCaseIds3d[i] = func_800e0d78(flags, 1, descs->hitName3d, 0, (EvtScriptCode *)script, cur);
        wp->mapDoorActiveMask |= (1U << i);
    }
    memset(wp->mapDoorEvents, 0, sizeof(wp->mapDoorEvents));
    animPoseEntry("OFF_doorR_v", 0);
    animPoseEntry("OFF_doorL_v", 0);
    animPoseEntry("OFF_doorR", 0);
    animPoseEntry("OFF_doorL", 0);
    animPoseEntry("OFF_door_bg", 0);
    return EVT_RET_CONTINUE;
}

s32 evt_door_enable_disable_map_door_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    s32 i;
    EvtVar * args = entry->pCurData;
    s32 enable = evtGetValue(entry, args[0]);
    const char * name = (const char *)evtGetValue(entry, args[1]);
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        return EVT_RET_CONTINUE;

    if (enable != 0)
    {
        u32 mask = 1U << i;
        if (wp->mapDoorActiveMask & mask)
            return EVT_RET_CONTINUE;
        void * cur[13];
        MapDoorDesc * desc = &wp->mapDoorDescs[i];
        cur[0] = desc;
        u32 flags = 5;
        u8 * script = lbl_80415e04;
        if (desc->flags & 0x8000)
            flags |= 0x4000;
        if (desc->flags & 0x10)
            flags |= 0x100;
        if (desc->flags & 0x20)
            flags |= 0x200;
        if (desc->flags & 0x40)
            flags |= 0x400;
        if (desc->flags & 0x400)
            script = lbl_80417598;
        if (desc->hitName2d != NULL)
            wp->mapDoorCaseIds2d[i] = func_800e0d78(flags, 1, desc->hitName2d, 0, (EvtScriptCode *)script, cur);
        if (desc->hitName3d != NULL)
            wp->mapDoorCaseIds3d[i] = func_800e0d78(flags, 1, desc->hitName3d, 0, (EvtScriptCode *)script, cur);
        wp->mapDoorActiveMask |= mask;
    }
    else
    {
        u32 mask = 1U << i;
        if (!(wp->mapDoorActiveMask & mask))
            return EVT_RET_CONTINUE;
        caseDelete(wp->mapDoorCaseIds2d[i]);
        caseDelete(wp->mapDoorCaseIds3d[i]);
        wp->mapDoorActiveMask &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_door_add_map_door_desc_to_unk_mask(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    s32 remove = evtGetValue(entry, args[0]);
    const char * name = (const char *)evtGetValue(entry, args[1]);
    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        return EVT_RET_CONTINUE;
    if (remove != 0)
        wp->mapDoorUnkMask &= ~(1U << i);
    else
        wp->mapDoorUnkMask |= (1U << i);
    return EVT_RET_CONTINUE;
}

s32 func_800e45c8(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 idx = evtGetValue(entry, args[1]);
    EvtScriptCode * script = (EvtScriptCode *)evtGetValue(entry, args[2]);
    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        return EVT_RET_CONTINUE;
    {
        EvtScriptCode ** evts = wp->mapDoorEvents[i];
        evts[idx] = script;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e468c(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    if (evtGetValue(entry, entry->pCurData[0]) != 0)
        wp->flags |= 0x20;
    else
        wp->flags &= ~0x20;
    return EVT_RET_CONTINUE;
}

s32 evt_door_get_map_door_desc(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->mapDoorDescNum)
        __assert2("evt_door.c", 0x15cc, "i < wp->mapdoor_desc_num", "\x1b[33mそんな名前のドアはありません [%s]\x1b[0m\n", name);
    evtSetValue(entry, args[0], (s32)&wp->mapDoorDescs[i]);
    return EVT_RET_CONTINUE;
}

s32 func_800e47a8(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    MarioWork * mp = marioGetPtr();
    Vec3 pos, nrm, dir;
    if (mp->trigFlags & 0x10000000)
    {
        mp->trigFlags &= ~0x10000000;
        evtSetValue(entry, args[1], 0);
        evtSetValue(entry, args[2], 0);
        evtSetFloat(entry, args[3], *(f32 *)((u8 *)mp + 0xd4c));
        evtSetFloat(entry, args[4], *(f32 *)((u8 *)mp + 0xd50));
        evtSetFloat(entry, args[5], *(f32 *)((u8 *)mp + 0xd54));
        return EVT_RET_CONTINUE;
    }

    if (gp->flags & 4)
    {
        if (strcmp(gp->mapName, "sp4_11") == 0)
        {
            Vec3 v = {-50.0f, 0.0f, 0.0f};
            gp->savePosition = v;
        }
        else if (strcmp(gp->mapName, "sp1_02") == 0)
        {
            Vec3 v = {1700.0f, 120.0f, 0.0f};
            gp->savePosition = v;
        }
        else if (strcmp(gp->mapName, "sp3_02") == 0)
        {
            Vec3 v = {700.0f, 50.0f, 0.0f};
            gp->savePosition = v;
        }
        else if (strcmp(gp->mapName, "gn2_02") == 0)
        {
            Vec3 v = {1737.5f, 0.0f, 0.0f};
            gp->savePosition = v;
        }

        if (evtGetValue(entry, GSW(0)) > 135)
        {
            if (strncmp(gp->mapName, "sp1", 3) == 0 || strncmp(gp->mapName, "sp3", 3) == 0)
                mp->dispFlags |= 0x00400000;
        }
        if (evtGetValue(entry, GSWF(4)) != 0)
            mp->dispFlags |= 0x00800000;
        if (evtGetValue(entry, GSWF(3)) != 0)
            guideGetWork()->flag0 &= ~0x80;
        else
            guideGetWork()->flag0 |= 0x80;
        if (pouchGetHp() <= 1)
            pouchSetHp(1);
        *(s32 *)((u8 *)pouchGetPtr() + 0x14) = 10;
        if (evtGetValue(entry, GSWF(1)) != 0)
            marioAddTamara();
        if (evtGetValue(entry, GSWF(2)) != 0)
            marioAddAngeko();
        ((void (*)(s32))marioChangeCharacter)(evtGetValue(NULL, GSW(23)));
        if (evtGetValue(NULL, GSW(21)) == 0)
        {
            evtSetValue(entry, args[1], 3);
            evtSetValue(entry, args[2], 0);
            evtSetFloat(entry, args[3], gp->savePosition.x);
            evtSetFloat(entry, args[4], gp->savePosition.y);
            evtSetFloat(entry, args[5], gp->savePosition.z);
            return EVT_RET_CONTINUE;
        }
    }

    s32 i;
    for (i = 0; i < wp->mapDoorDescNum; i++)
    {
        if (strcmp(wp->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i < wp->mapDoorDescNum)
    {
        if (!(wp->mapDoorDescs[i].flags & 0x20008))
        {
            ((void (*)(const char *, Vec3 *))hitObjGetPos)(wp->mapDoorDescs[i].hitName2d, &pos);
        }
        else
        {
            ((void (*)(const char *, Vec3 *))hitObjGetPos)(wp->mapDoorDescs[i].hitName3d, &pos);
            ((void (*)(const char *, Vec3 *))hitObjGetNormal)(wp->mapDoorDescs[i].hitName3d, &nrm);
            pos.x += nrm.x * func_801317a0();
        }
        if (!(wp->mapDoorDescs[i].flags & 0x1000))
        {
            pos.z = 0.0f;
        }
        else
        {
            ((void (*)(const char *, Vec3 *))hitObjGetNormal)(wp->mapDoorDescs[i].hitName2d, &nrm);
            if (strcmp(gp->mapName, "an1_06") == 0)
                pos.z += 100.0f * nrm.z;
            else
                pos.z += 25.0f * nrm.z;
        }

        if (wp->mapDoorDescs[i].flags & 0x10)
        {
            Vec3 d = {0.0f, 1.0f, 0.0f};
            dir = d;
        }
        else if (wp->mapDoorDescs[i].flags & 0x20)
        {
            Vec3 d = {-1.0f, 0.0f, 0.0f};
            dir = d;
        }
        else if (wp->mapDoorDescs[i].flags & 0x40)
        {
            Vec3 d = {1.0f, 0.0f, 0.0f};
            dir = d;
        }
        else
        {
            Vec3 d = {0.0f, -1.0f, 0.0f};
            dir = d;
        }

        f32 hitX, hitY, hitZ, dist = 0.0f, nx, ny, nz;
        s32 hit = hitCheckFilter(pos.x, 1.0f + pos.y, pos.z, dir.x, dir.y, dir.z, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
        if (wp->mapDoorDescs[i].flags & 2)
        {
            Vec3 p1, p2;
            hit = 0;
            pos.y -= 20.0f;
            ((void (*)(const char *, Vec3 *, Vec3 *))func_80090270)(wp->mapDoorDescs[i].name_l, &p1, &p2);
            pos.y = p1.y;
        }
        if (hit != 0)
        {
            evtSetValue(entry, args[1], 2);
            evtSetValue(entry, args[2], (s32)&wp->mapDoorDescs[i]);
            evtSetFloat(entry, args[3], hitX);
            evtSetFloat(entry, args[4], hitY);
            evtSetFloat(entry, args[5], hitZ);
        }
        else
        {
            evtSetValue(entry, args[1], 2);
            evtSetValue(entry, args[2], (s32)&wp->mapDoorDescs[i]);
            evtSetFloat(entry, args[3], pos.x);
            evtSetFloat(entry, args[4], pos.y);
            evtSetFloat(entry, args[5], pos.z);
        }
        if (wp->mapDoorDescs[i].flags & 4)
        {
            Vec3 pL, pR;
            ((void (*)(const char *, Vec3 *))mapObjGetPos)(wp->mapDoorDescs[i].name_l, &pL);
            ((void (*)(const char *, Vec3 *))mapObjGetPos)(wp->mapDoorDescs[i].name_r, &pR);
            ((void (*)(f32, f32, f32))func_80066558)((pL.x + pR.x) * 0.5f, (pL.y + pR.y) * 0.5f, (pL.z + pR.z) * 0.5f);
        }
        else
        {
            Vec3 pL;
            ((void (*)(const char *, Vec3 *))mapObjGetPos)(wp->mapDoorDescs[i].name_l, &pL);
            ((void (*)(f32, f32, f32))func_80066558)(pL.x, pL.y, pL.z);
        }
        return EVT_RET_CONTINUE;
    }

    for (i = 0; i < wp->dokanDescNum; i++)
    {
        if (strcmp(wp->dokanDescs[i].name, name) == 0)
            break;
    }
    if (i < wp->dokanDescNum)
    {
        ((void (*)(const char *, Vec3 *))hitObjGetPos)(wp->dokanDescs[i].hitName3d, &pos);
        u16 dflags = wp->dokanDescs[i].flags;
        if (dflags & 0x10)
        {
            Vec3 d = {0.0f, 1.0f, 0.0f};
            dir = d;
        }
        else if (dflags & 0x20)
        {
            Vec3 d = {-1.0f, 0.0f, 0.0f};
            dir = d;
        }
        else if (dflags & 0x40)
        {
            Vec3 d = {1.0f, 0.0f, 0.0f};
            dir = d;
        }
        else
        {
            Vec3 d = {0.0f, -1.0f, 0.0f};
            dir = d;
        }
        f32 hitX, hitY, hitZ, dist, nx, ny, nz;
        s32 hit = 0;
        s32 scriptNum = wp->dokanDescs[i].scriptNumber;
        if (scriptNum == 0)
        {
            dist = 0.0f;
            hit = hitCheckFilter(pos.x, 100.0f + pos.y, pos.z, 0.0f, -dir.y, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
        }
        else if (scriptNum == 1)
        {
            dist = 0.0f;
            hit = hitCheckFilter(pos.x, 100.0f * dir.y + pos.y, pos.z, 0.0f, -dir.y, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
            if (hit != 0)
                hitY += dir.y * (5.0f + func_801318f8());
        }
        else if (scriptNum == 2)
        {
            dist = 0.0f;
            hit = hitCheckFilter(100.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
            if (hit != 0)
                hitX += func_801317a0() * 0.5f;
        }
        else if (scriptNum == 3)
        {
            if (dflags & 0x800)
            {
                dist = 0.0f;
                hit = hitCheckFilter(100.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                if (hit != 0)
                    hitX += func_801317a0() * 0.5f;
            }
            else
            {
                dist = 0.0f;
                hit = hitCheckFilter(pos.x - 100.0f, pos.y, pos.z, 1.0f, 0.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz);
                if (hit != 0)
                    hitX -= func_801317a0() * 0.5f;
            }
        }
        if (hit != 0)
        {
            evtSetValue(entry, args[1], 1);
            evtSetValue(entry, args[2], (s32)&wp->dokanDescs[i]);
            evtSetFloat(entry, args[3], hitX);
            evtSetFloat(entry, args[4], hitY);
            evtSetFloat(entry, args[5], hitZ);
        }
        else
        {
            evtSetValue(entry, args[1], 1);
            evtSetValue(entry, args[2], (s32)&wp->dokanDescs[i]);
            evtSetFloat(entry, args[3], pos.x);
            evtSetFloat(entry, args[4], pos.y);
            evtSetFloat(entry, args[5], pos.z);
        }
        return EVT_RET_CONTINUE;
    }

    if (strlen(name) == 0)
    {
        MapData * md = mapDataPtr(gp->mapName);
        if (md != NULL)
        {
            if (md->fallbackDoorName == NULL)
            {
                evtSetValue(entry, args[1], 3);
                evtSetValue(entry, args[2], 0);
                evtSetFloat(entry, args[3], md->fallbackSpawnPos.x);
                evtSetFloat(entry, args[4], md->fallbackSpawnPos.y);
                evtSetFloat(entry, args[5], md->fallbackSpawnPos.z);
                return EVT_RET_CONTINUE;
            }
            ((void (*)(const char *, Vec3 *))mapObjGetPos)(md->fallbackDoorName, &pos);
            if (fabs((f64)pos.z) > 250.0)
                pos.z += 25.0f;
            else
                pos.z = 0.0f;
            f32 hitX, hitY, hitZ, dist = 0.0f, nx, ny, nz;
            if (hitCheckFilter(pos.x, 25.0f + pos.y, pos.z, 0.0f, -1.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz))
            {
                evtSetValue(entry, args[1], 3);
                evtSetValue(entry, args[2], 0);
                evtSetFloat(entry, args[3], hitX);
                evtSetFloat(entry, args[4], hitY);
                evtSetFloat(entry, args[5], hitZ);
            }
            else
            {
                evtSetValue(entry, args[1], 3);
                evtSetValue(entry, args[2], 0);
                evtSetFloat(entry, args[3], pos.x);
                evtSetFloat(entry, args[4], pos.y);
                evtSetFloat(entry, args[5], pos.z);
            }
            return EVT_RET_CONTINUE;
        }
    }

    ((void (*)(const char *, Vec3 *))mapObjGetPos)(name, &pos);
    pos.z = 0.0f;
    f32 hitX, hitY, hitZ, dist = 0.0f, nx, ny, nz;
    if (hitCheckFilter(pos.x, 25.0f + pos.y, 0.0f, 0.0f, -1.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &dist, &nx, &ny, &nz))
    {
        evtSetValue(entry, args[1], 3);
        evtSetValue(entry, args[2], 0);
        evtSetFloat(entry, args[3], hitX);
        evtSetFloat(entry, args[4], hitY);
        evtSetFloat(entry, args[5], 0.0f);
    }
    else
    {
        evtSetValue(entry, args[1], 3);
        evtSetValue(entry, args[2], 0);
        evtSetFloat(entry, args[3], pos.x);
        evtSetFloat(entry, args[4], pos.y);
        evtSetFloat(entry, args[5], 0.0f);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e56b4(EvtEntry * entry, bool firstRun)
{
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * s1 = (const char *)evtGetValue(entry, args[0]);
    const char * s2 = (const char *)evtGetValue(entry, args[1]);
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjs1[2] != NULL && strcmp(((const char * (*)(void *))hitGetName)(mp->hitObjs1[2]), s2) == 0)
        return EVT_RET_BLOCK_WEAK;
    if (mp->hitObjs1[6] != NULL)
    {
        if (strcmp(((const char * (*)(void *))hitGetName)(mp->hitObjs1[6]), s1) == 0)
            return EVT_RET_BLOCK_WEAK;
        if (strcmp(((const char * (*)(void *))hitGetName)(mp->hitObjs1[6]), s2) == 0)
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

DokanDesc * evt_door_get_dokan_descs()
{
    return wp->dokanDescs;
}

s32 evt_door_get_dokan_desc_num()
{
    return wp->dokanDescNum;
}

MapDoorDesc * evt_door_get_map_door_descs()
{
    return wp->mapDoorDescs;
}

s32 evt_door_get_map_door_desc_num()
{
    return wp->mapDoorDescNum;
}
