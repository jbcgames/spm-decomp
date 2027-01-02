#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/npcdrv.h>
#include <spm/hitdrv.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

extern void * func_80130e80(s32 idx);
extern void * func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern void func_800c977c(void * ptr, s32 a1);
extern const char * lbl_80db0318[];

s32 func_80c5d83c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d8ac(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d928(EvtEntry * entry, bool isFirstCall);
const char * func_80c5da5c(const char * name);
const char * func_80c5dac4(const char * name);
s32 func_80c5db9c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5de8c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5df5c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5e054(EvtEntry * entry, bool isFirstCall);
s32 func_80c5e0d0(EvtEntry * entry, bool isFirstCall);

s32 func_80c5d83c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    u8 * npc = (u8 *)npcNameToPtr_NoAssert((const char *)evtGetValue(entry, entry->pCurData[0]));
    if (npc != NULL)
    {
        *(f32 *)(npc + 0x118) = 0.0f;
        *(f32 *)(npc + 0x11c) = 0.0f;
        *(f32 *)(npc + 0x120) = 0.0f;
        *(f32 *)(npc + 0x124) = 0.0f;
        *(f32 *)(npc + 0x128) = 0.0f;
        *(f32 *)(npc + 0x12c) = 0.0f;
        *(f32 *)(npc + 0x130) = 0.0f;
        *(f32 *)(npc + 0x134) = 0.0f;
        *(f32 *)(npc + 0x138) = 0.0f;
        *(f32 *)(npc + 0x13c) = 0.0f;
        *(f32 *)(npc + 0x140) = 0.0f;
        *(f32 *)(npc + 0x144) = 0.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5d8ac(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 idx = evtGetValue(entry, entry->pCurData[0]);
    mapObjFlagOff(0, lbl_80db0318[idx], 1);
    s32 prev = idx - 1;
    if (prev < 0)
    {
        prev = 4;
    }
    mapObjFlagOn(0, lbl_80db0318[prev], 1);
    return EVT_RET_CONTINUE;
}

s32 func_80c5d928(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    f32 dx = evtGetFloat(entry, args[2]);
    evtGetFloat(entry, args[3]);
    f32 dz = evtGetFloat(entry, args[4]);

    u8 * p = (u8 *)func_80130e80(0);
    if (p == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (*(void **)(p + 0x30) == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (strcmp(name1, hitGetName(*(HitObj **)(p + 0x30))) != 0 &&
        strcmp(name2, hitGetName(*(HitObj **)(p + 0x30))) != 0)
    {
        return EVT_RET_CONTINUE;
    }

    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return EVT_RET_CONTINUE;
}

const char * func_80c5da5c(const char * name)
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

const char * func_80c5dac4(const char * name)
{
    s8 ch = *(s8 *)((u8 *)marioGetPtr() + 0x38);
    if (ch == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_5";
        }
        if (strcmp(name, "T_1") == 0)
        {
            return "T_1D";
        }
    }
    else if (ch == 2)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_5";
        }
        if (strcmp(name, "T_1") == 0)
        {
            return "T_1K";
        }
    }
    return name;
}

s32 func_80c5db9c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    Vec3 objPos;
    Vec3 marioPos;
    u8 * mp = (u8 *)marioGetPtr();
    mapObjGetPos("yossy", &objPos);

    objPos.x = (f32)(s32)(1000.0f * objPos.x + (objPos.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    objPos.y = (f32)(s32)(1000.0f * objPos.y + (objPos.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    objPos.z = (f32)(s32)(1000.0f * objPos.z + (objPos.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;

    marioPos.x = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x5c) + (*(f32 *)(mp + 0x5c) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    marioPos.y = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x60) + (*(f32 *)(mp + 0x60) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    marioPos.z = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x64) + (*(f32 *)(mp + 0x64) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;

    evtSetFloat(entry, args[0], angleABf(objPos.x, objPos.z, marioPos.x, marioPos.z));
    evtSetFloat(entry, args[1], distABf(objPos.x, objPos.z, marioPos.x, marioPos.z));
    return EVT_RET_CONTINUE;
}

s32 func_80c5de8c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 a0 = evtGetFloat(entry, args[0]);
    f32 a1 = evtGetFloat(entry, args[1]);
    s32 res;
    if (a0 > 315.0f && a1 < 45.0f)
    {
        res = 0;
    }
    else if (a0 < 45.0f && a1 > 315.0f)
    {
        res = 1;
    }
    else
    {
        res = !(a0 < a1);
    }
    evtSetValue(entry, args[2], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c5df5c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 a0 = evtGetFloat(entry, args[0]);
    f32 a1 = evtGetFloat(entry, args[1]);
    f32 a2 = evtGetFloat(entry, args[2]);
    f32 d1 = compAngle(a0, a1);
    f32 d2 = compAngle(a0, a2);
    s32 res = 0;
    if (d1 * d2 < 0.0f && __fabsf(d1) < 45.0f && __fabsf(d2) < 45.0f)
    {
        res = 1;
    }
    evtSetValue(entry, args[3], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c5e054(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    s32 res = 0;
    if (*(void **)(mp + 0x1dc) != NULL)
    {
        if (*(f32 *)(mp + 0x1a8) > 10.0f)
        {
            res = 1;
        }
    }
    else
    {
        res = 1;
    }
    evtSetValue(entry, args[0], res);
    return EVT_RET_CONTINUE;
}

s32 func_80c5e0d0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    void * p = func_800c7944(14, x, y, z, 1.5f);
    func_800c977c(p, 9);
    return EVT_RET_CONTINUE;
}

}
