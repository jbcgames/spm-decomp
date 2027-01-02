#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/mapdrv.h>
#include <spm/itemdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <msl/string.h>

extern "C" {

extern void __assert(const char * file, s32 line, const char * expr);
extern void func_800a95fc(s32 mode, f32 x, f32 y, f32 z, f32 scale);
extern s32 lbl_80dad688[];
extern s32 lbl_80f64ff8[];

const char * func_80c5d21c(const char * name);
s32 func_80c5d284(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d324(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d3dc(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d468(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d4f4(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d5f4(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d664(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d700(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d7b4(EvtEntry * entry, bool isFirstCall);

const char * func_80c5d21c(const char * name)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1B";
        }
    }
    return name;
}

s32 func_80c5d284(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 no = evtGetValue(entry, args[0]);
    if ((0 <= no && no <= 4) == false)
    {
        __assert("gn2_02.c", 0x1a0, "0 <= no && no <= 4");
    }
    evtSetValue(entry, args[1], lbl_80dad688[no]);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d324(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 * p;
    s32 * dst = lbl_80f64ff8;
    EvtVar * args = entry->pCurData;
    s32 count = 0;
    s32 items[4] = { 0x1e, 0x1f, 0x20, 0 };
    for (p = items; *p != 0; p++)
    {
        if (pouchCheckHaveItem(*p))
        {
            count++;
            *dst++ = *p;
        }
    }
    lbl_80f64ff8[count] = -1;
    evtSetValue(entry, args[0], count);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d3dc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    s32 res;
    switch (val)
    {
        case 0x1e:
            res = 1;
            break;
        case 0x1f:
            res = 2;
            break;
        case 0x20:
            res = 3;
            break;
        default:
            res = 0;
            break;
    }
    evtSetValue(entry, args[1], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d468(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    s32 res;
    switch (val)
    {
        case 1:
            res = 0x1e;
            break;
        case 2:
            res = 0x1f;
            break;
        case 3:
            res = 0x20;
            break;
        default:
            res = 0;
            break;
    }
    evtSetValue(entry, args[1], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d4f4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 itemType = evtGetValue(entry, args[1]);
    s32 playSfx = evtGetValue(entry, args[2]);
    Vec3 pos;
    mapObjGetPos(name, &pos);
    pos.z += 1.0f;
    u8 * item = (u8 *)itemEntry(name, itemType, 0, pos.x, pos.y - 31.0f, pos.z, NULL, 0);
    *(u32 *)item |= 2;
    if (*(u32 **)(item + 0x24) != NULL)
    {
        **(u32 **)(item + 0x24) |= 0x400;
    }
    if (playSfx != 0)
    {
        spsndSFXOn_3D("SFX_MAP_SEKIBAN_SET1", &pos);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5d5f4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * str = (const char *)evtGetValue(entry, args[0]);
    if (str != NULL)
    {
        evtSetValue(entry, args[1], (s32)strlen(str));
    }
    else
    {
        evtSetValue(entry, args[1], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5d664(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    func_800a95fc(0, x, y, z, 1.0f);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d700(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 flag = evtGetValue(entry, entry->pCurData[0]);
    u8 * wp = (u8 *)npcGetWorkPtr();
    u8 * npc = *(u8 **)(wp + 8);
    s32 i;
    if (flag != 0)
    {
        for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748)
        {
            if (*(u32 *)(npc + 0x35c) & 1)
            {
                *(u32 *)(npc + 0xc) &= ~0x10000000;
            }
        }
    }
    else
    {
        for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748)
        {
            if (*(u32 *)(npc + 0x35c) & 1)
            {
                *(u32 *)(npc + 0xc) |= 0x10000000;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5d7b4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    u8 * wp = (u8 *)npcGetWorkPtr();
    s32 num = *(s32 *)(wp + 4);
    u8 * npc = *(u8 **)(wp + 8);
    const char * found = NULL;
    s32 i;
    for (i = 0; i < num; i++, npc += 0x748)
    {
        if ((*(u32 *)(npc + 0x35c) & 1) && *(s32 *)(npc + 0x49c) == 0x75)
        {
            found = (const char *)(npc + 0x24);
            break;
        }
    }
    evtSetValue(entry, args[0], (s32)found);
    return EVT_RET_CONTINUE;
}

}
