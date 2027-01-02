#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void func_800b357c(s32, f32, f32, f32);
extern void * func_80094e44(s32, f32, f32, f32);
extern void func_800953e0(void *, s32, s32, s32, s32);
extern void func_800952fc(void *, f32);
extern void func_800953c0(void *, s32);
extern void func_80095244(void *, f32, f32, f32);
extern void func_80095258(void *, f32 *, f32 *, f32 *);
extern void func_8009530c(void *, s32);
extern void func_80095318(void *, s32);
extern void func_800953b4(void *, s32);

const char * func_80c7e30c(const char * animName);
const char * func_80c7e374(const char * animName);
const char * func_80c7e3fc(const char * animName);
s32 func_80c7e46c(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e4f0(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e598(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e644(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e6c8(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e724(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e860(EvtEntry * entry, bool isFirstCall);

const char * func_80c7e30c(const char * animName)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(animName, "S_1") == 0)
    {
        return "S_1B";
    }
    return animName;
}

const char * func_80c7e374(const char * animName)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1)
    {
        if (strcmp(animName, "S_1") == 0)
        {
            return "T_9C";
        }
        if (strcmp(animName, "T_1") == 0)
        {
            return "T_9B";
        }
    }
    return animName;
}

const char * func_80c7e3fc(const char * animName)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) != 1)
    {
        return animName;
    }
    if (strcmp(animName, "S_1") != 0)
    {
        return animName;
    }
    return "S_1B";
}

s32 func_80c7e46c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_800b357c(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e4f0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    void * eff;
    (void)isFirstCall;

    eff = func_80094e44(type, 0.0f, 0.0f, 0.0f);
    func_800953e0(eff, 1, 1, 1, 1);
    func_800952fc(eff, 0.0f);
    func_800953c0(eff, 1);
    effSetName((EffEntry *)eff, name);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e598(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    (void)isFirstCall;

    func_80095244(effNameToPtr(name), x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e644(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x, y, z;
    (void)isFirstCall;

    func_80095258(effNameToPtr(name), &x, &y, &z);
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e6c8(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    EffEntry * eff = effNameToPtr((const char *)evtGetValue(entry, args[0]));
    (void)isFirstCall;

    func_8009530c(eff, 1);
    func_80095318(eff, 1);
    func_800953b4(eff, 1);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e724(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 startAngle = evtGetFloat(entry, args[1]);
    EffEntry * eff = effNameToPtr(name);
    f32 s, c;
    f32 tx, ty, tz;

    if (isFirstCall)
    {
        *(f32 *)&entry->tempS[0] = startAngle;
        *(f32 *)&entry->tempS[1] = 0.0f;
        func_80095258(eff, (f32 *)&entry->tempS[2], (f32 *)((u8 *)entry + 0x80), (f32 *)((u8 *)entry + 0x84));
    }

    sincosf(*(f32 *)&entry->tempS[0], &s, &c);
    tx = 60.0f * s;
    ty = 60.0f * c + 135.0f;
    if (*(f32 *)&entry->tempS[1] < 1.0f)
    {
        f32 t = *(f32 *)&entry->tempS[1];
        f32 sx = *(f32 *)&entry->tempS[2];
        f32 sy = *(f32 *)((u8 *)entry + 0x80);
        tx = sx + t * (tx - sx);
        ty = sy + t * (ty - sy);
        tz = *(f32 *)((u8 *)entry + 0x84);
        *(f32 *)&entry->tempS[1] = t + 0.01f;
    }
    else
    {
        tz = *(f32 *)((u8 *)entry + 0x84);
    }

    func_80095244(eff, tx, ty, tz);
    *(f32 *)&entry->tempS[0] = reviseAngle(*(f32 *)&entry->tempS[0] - 1.0f);
    return 0;
}

s32 func_80c7e860(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 t = evtGetFloat(entry, args[2]);
    f32 outX, outY;
    (void)isFirstCall;

    if (t >= 1.0f)
    {
        outX = 0.0f;
        outY = 135.0f;
    }
    else
    {
        outX = x + -x * t;
        outY = y + t * (135.0f - y);
    }

    evtSetFloat(entry, args[3], outX);
    evtSetFloat(entry, args[4], outY);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
