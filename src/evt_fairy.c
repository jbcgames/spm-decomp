#include <common.h>
#define PSVECDistance _hdr_PSVECDistance
#define PSVECSubtract _hdr_PSVECSubtract
#define PSVECNormalize _hdr_PSVECNormalize
#include <wii/mtx.h>
#undef PSVECDistance
#undef PSVECSubtract
#undef PSVECNormalize
#include <wii/os.h>
#include <msl/math.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#define fairyIdEnterRunMode2 _hdr_fairyIdEnterRunMode2
#define func_8011d300 _hdr_func_8011d300
#define func_8011f3b0 _hdr_func_8011f3b0
#define func_8011ea48 _hdr_func_8011ea48
#include <spm/fairy.h>
#undef fairyIdEnterRunMode2
#undef func_8011d300
#undef func_8011f3b0
#undef func_8011ea48
#include <spm/system.h>

extern "C" {

f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
void PSVECSubtract(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void PSVECNormalize(const Vec3 * src, Vec3 * unit);
f32 marioGameGetSpeedScale(void);

void fairyIdEnterRunMode2(s32 id);
void func_8011d300(s32 id);
void func_8011f3b0(FairyEntry * fairy, Vec3 * dir, f32 time, f32 speed);
s32 func_8011ea48(FairyEntry * fairy);
void func_80130c80(s32 param_1);
void func_800698ac(s32 param_1);
f32 func_801504e8(f32 angle);
f32 func_80150688(f32 angle);

s32 evt_fairy_get_num(EvtEntry * entry, bool isFirstCall);
s32 func_800e7324(EvtEntry * entry, bool isFirstCall);
s32 func_800e7380(EvtEntry * entry, bool isFirstCall);
s32 func_800e73b0(EvtEntry * entry, bool isFirstCall);
s32 func_800e73e0(EvtEntry * entry, bool isFirstCall);
s32 func_800e7404(EvtEntry * entry, bool isFirstCall);
s32 func_800e7428(EvtEntry * entry, bool isFirstCall);
s32 func_800e7458(EvtEntry * entry, bool isFirstCall);
s32 func_800e747c(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_set_pos(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_set_pos_all(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_get_pos(EvtEntry * entry, bool isFirstCall);
s32 func_800e76d4(EvtEntry * entry, bool isFirstCall);
s32 func_800e7784(EvtEntry * entry, bool isFirstCall);
s32 func_800e77d0(EvtEntry * entry, bool isFirstCall);
s32 func_800e7868(EvtEntry * entry, bool isFirstCall);
s32 func_800e7900(EvtEntry * entry, bool isFirstCall);
s32 func_800e7aec(EvtEntry * entry, bool isFirstCall);
s32 func_800e7b78(EvtEntry * entry, bool isFirstCall);
s32 func_800e7bdc(EvtEntry * entry, bool isFirstCall);
s32 func_800e7d88(EvtEntry * entry, bool isFirstCall);
s32 func_800e7f3c(EvtEntry * entry, bool isFirstCall);
s32 func_800e80ec(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_flag_onoff(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_flag_onoff_all(EvtEntry * entry, bool isFirstCall);
s32 func_800e82dc(EvtEntry * entry, bool isFirstCall);
s32 func_800e8350(EvtEntry * entry, bool isFirstCall);
s32 func_800e840c(EvtEntry * entry, bool isFirstCall);
s32 func_800e8468(EvtEntry * entry, bool isFirstCall);
s32 evt_fairy_reset(EvtEntry * entry, bool isFirstCall);
s32 func_800e8518(EvtEntry * entry, bool isFirstCall);
s32 func_800e86dc(EvtEntry * entry, bool isFirstCall);
s32 func_800e8748(EvtEntry * entry, bool isFirstCall);
s32 func_800e87ac(EvtEntry * entry, bool isFirstCall);
s32 func_800e8824(EvtEntry * entry, bool isFirstCall);

#define FAIRY_F32(f, off) (*(f32 *) ((u8 *) (f) + (off)))
#define FAIRY_S32(f, off) (*(s32 *) ((u8 *) (f) + (off)))
#define FAIRY_VEC(f, off) (*(Vec3 *) ((u8 *) (f) + (off)))
#define EVT_F32(e, off) (*(f32 *) ((u8 *) (e) + (off)))
#define EVT_S32(e, off) (*(s32 *) ((u8 *) (e) + (off)))
#define EVT_TIME(e, off) (*(OSTime *) ((u8 *) (e) + (off)))

s32 evt_fairy_get_num(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 numExtra = fairyGetNumExtra();
    s32 num = fairyGetNum();
    evtSetValue(entry, args[0], num + numExtra);
    return EVT_RET_CONTINUE;
}

s32 func_800e7324(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 mode = evtGetValue(entry, args[1]);
    fairyIdEnterRunMode(id, mode);
    return EVT_RET_CONTINUE;
}

s32 func_800e7380(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    fairyIdEnterRunMode0(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e73b0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    fairyIdEnterRunMode1(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e73e0(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    fairyAllEnterRunMode0();
    return EVT_RET_CONTINUE;
}

s32 func_800e7404(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    fairyAllEnterRunMode1();
    return EVT_RET_CONTINUE;
}

s32 func_800e7428(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    fairyIdEnterRunMode2(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e7458(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    fairyAllEnterRunMode2();
    return EVT_RET_CONTINUE;
}

s32 func_800e747c(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    FairyEntry * fairy = fairyGetEntries();
    s32 num = fairyGetNum();
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    for (s32 i = 0; i < num; i++, fairy++)
    {
        if (FAIRY_F32(fairy, 0x6c))
        {
            return EVT_RET_BLOCK_WEAK;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_set_pos(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairy->position.x = x;
        fairy->position.y = y;
        fairy->position.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_set_pos_all(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    fairySetAllPositions(&pos);
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_get_pos(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 x, y, z;
    if (fairy != NULL)
    {
        x = fairy->position.x;
        y = fairy->position.y;
        z = fairy->position.z;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return EVT_RET_CONTINUE;
}

s32 func_800e76d4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        FAIRY_F32(fairy, 0x80) = x;
        FAIRY_F32(fairy, 0x84) = y;
        FAIRY_F32(fairy, 0x88) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7784(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        FAIRY_F32(fairy, 0x74) = 270.0f;
        FAIRY_F32(fairy, 0x78) = 0.0f;
        FAIRY_F32(fairy, 0x7c) = 0.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e77d0(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    s32 i;
    s32 num = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < num; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            FAIRY_F32(fairy, 0x74) = 270.0f;
            FAIRY_F32(fairy, 0x78) = 0.0f;
            FAIRY_F32(fairy, 0x7c) = 0.0f;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7868(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    s32 i;
    s32 num = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < num; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            FAIRY_F32(fairy, 0x74) = 90.0f;
            FAIRY_F32(fairy, 0x78) = 180.0f;
            FAIRY_F32(fairy, 0x7c) = 180.0f;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7900(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 targetAngle = evtGetFloat(entry, args[1]);
    s32 msec = evtGetValue(entry, args[2]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 frames = (60.0f * (f32) msec) / 1000.0f;
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        EVT_F32(entry, 0x74) = FAIRY_F32(fairy, 0x78);
        EVT_F32(entry, 0x78) = 0.0f;
        if (frames <= 0.0f)
        {
            f32 rounded = (f32) (f64) targetAngle;
            FAIRY_F32(fairy, 0x78) = targetAngle;
            FAIRY_F32(fairy, 0x7c) = rounded;
            FAIRY_F32(fairy, 0x74) = func_80150688(rounded);
            return EVT_RET_CONTINUE;
        }
    }

    s32 ret = EVT_RET_BLOCK_WEAK;
    f32 goal = func_801504e8(270.0f - targetAngle);
    f32 step = ((goal - EVT_F32(entry, 0x74)) / frames) * marioGameGetSpeedScale();
    FAIRY_F32(fairy, 0x78) = reviseAngle(FAIRY_F32(fairy, 0x78) + step);
    EVT_F32(entry, 0x78) += marioGameGetSpeedScale();
    if (EVT_F32(entry, 0x78) >= frames)
    {
        FAIRY_F32(fairy, 0x7c) = FAIRY_F32(fairy, 0x78);
        ret = EVT_RET_CONTINUE;
    }
    else
    {
        if (step == 0.0f || (step > 0.0f && FAIRY_F32(fairy, 0x78) >= goal) ||
            (step < 0.0f && FAIRY_F32(fairy, 0x78) <= goal))
        {
            FAIRY_F32(fairy, 0x78) = goal;
        }
    }

    FAIRY_F32(fairy, 0x74) = func_80150688(FAIRY_F32(fairy, 0x7c) = FAIRY_F32(fairy, 0x78));
    return ret;
}

s32 func_800e7aec(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 angle = evtGetFloat(entry, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        f32 rev = reviseAngle(angle);
        f32 rounded = (f32) (f64) rev;
        FAIRY_F32(fairy, 0x78) = rev;
        FAIRY_F32(fairy, 0x7c) = rounded;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7b78(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 dir = (fairy != NULL) ? FAIRY_F32(fairy, 0x78) : 0.0f;
    evtSetFloat(entry, args[1], dir);
    return EVT_RET_CONTINUE;
}

void _evt_fairy_rodata_dummy(void);
void _evt_fairy_rodata_dummy(void)
{
    __assert2("evt_fairy.c", 0, "msec > 0",
              "FAIRY_MOVE_POS() \x82\xcc\x8e\x9e\x8a\xd4\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
}

s32 func_800e7bdc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    f32 speed = evtGetFloat(entry, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        f32 dist = distABf(fairy->position.x, fairy->position.z, x, z);
        f32 angle = angleABf(fairy->position.x, fairy->position.z, x, z);
        f32 rad = 0.017453292f * angle;
        Vec3 dir = { 0.0f, 0.0f, 0.0f };
        dir.x = (f32) sin(rad);
        dir.z = -(f32) cos(rad);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
        {
            __assert2("evt_fairy.c", 0x20d, "v > 0.0f",
                      "FAIRY_MOVE_POS2() \x82\xcc\x91\xac\x93x\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        func_8011f3b0(fairy, &dir, dist / v, v);
    }

    if (fairy->runMode == 4)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7d88(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    s32 msec = evtGetValue(entry, args[4]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        Vec3 target;
        target.x = x;
        target.y = y;
        target.z = z;
        f32 frames = (60.0f * (f32) msec) / 1000.0f;
        if (!(msec > 0))
        {
            __assert2("evt_fairy.c", 0x22e, "msec > 0",
                      "FAIRY_FLY_POS() \x82\xcc\x8e\x9e\x8a\xd4\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        f32 dist = PSVECDistance(&fairy->position, &target);
        f32 zero = 0.0f;
        if (dist == zero)
        {
            return EVT_RET_CONTINUE;
        }
        Vec3 dir;
        PSVECSubtract(&target, &fairy->position, &dir);
        PSVECNormalize(&dir, &dir);
        func_8011f3b0(fairy, &dir, frames, dist / frames);
    }

    if (fairy->runMode == 4)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7f3c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    f32 speed = evtGetFloat(entry, args[4]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        Vec3 target;
        target.x = x;
        target.y = y;
        target.z = z;
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
        {
            __assert2("evt_fairy.c", 0x258, "v > 0.0f",
                      "FAIRY_FLY_POS2() \x82\xcc\x91\xac\x93x\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        f32 dist = PSVECDistance(&fairy->position, &target);
        f32 zero = 0.0f;
        if (dist == zero)
        {
            return EVT_RET_CONTINUE;
        }
        Vec3 dir;
        PSVECSubtract(&target, &fairy->position, &dir);
        PSVECNormalize(&dir, &dir);
        func_8011f3b0(fairy, &dir, dist / v, v);
    }

    if (fairy->runMode == 4)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e80ec(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    FAIRY_S32(fairy, 0x8) = val;
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_flag_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 onoff = evtGetValue(entry, args[0]);
    s32 id = evtGetValue(entry, args[1]);
    s32 flags = evtGetValue(entry, args[2]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (onoff != 0)
    {
        fairy->flag0 |= flags;
    }
    else
    {
        fairy->flag0 &= ~flags;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_flag_onoff_all(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 onoff = evtGetValue(entry, args[0]);
    s32 flags = evtGetValue(entry, args[1]);
    FairyEntry * fairy = fairyGetEntries();
    s32 num = fairyGetNum() + fairyGetNumExtra();
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    for (s32 i = 0; i < num; i++, fairy++)
    {
        if (onoff != 0)
        {
            fairy->flag0 |= flags;
        }
        else
        {
            fairy->flag0 &= ~flags;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e82dc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        evtSetValue(entry, args[1], 0);
    }
    else
    {
        evtSetValue(entry, args[1], fairy->runMode);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e8350(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        evtSetFloat(entry, args[1], 0.0f);
        evtSetFloat(entry, args[2], 0.0f);
        evtSetFloat(entry, args[3], 0.0f);
    }
    else
    {
        evtSetFloat(entry, args[1], FAIRY_F32(fairy, 0x60));
        evtSetFloat(entry, args[2], FAIRY_F32(fairy, 0x64));
        evtSetFloat(entry, args[3], FAIRY_F32(fairy, 0x68));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e840c(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    s32 i;
    s32 num = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < num; i++)
    {
        func_8011d300(i);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e8468(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    s32 i;
    s32 num = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < num; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            fairy->position.x = FAIRY_F32(fairy, 0x60);
            fairy->position.y = FAIRY_F32(fairy, 0x64);
            fairy->position.z = FAIRY_F32(fairy, 0x68);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_reset(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    func_80130c80(7);
    fairyReset();
    func_80130c80(8);
    return EVT_RET_CONTINUE;
}

s32 func_800e8518(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id;
    s32 startAlpha;
    s32 endAlpha;
    s32 msec;
    FairyEntry * fairy;
    s32 elapsed;
    s32 alpha;
    s32 ret;

    id = evtGetValue(entry, args[0]);
    startAlpha = evtGetValue(entry, args[1]);
    endAlpha = evtGetValue(entry, args[2]);
    msec = evtGetValue(entry, args[3]);
    fairy = fairyIdToPtr(id);

    if (isFirstCall)
    {
        if (fairy == NULL)
        {
            return EVT_RET_CONTINUE;
        }
        if (startAlpha < 0)
        {
            entry->tempS[0] = fairy->materialEvtColor.a;
        }
        else if (startAlpha <= 255)
        {
            entry->tempS[0] = startAlpha;
        }
        else
        {
            entry->tempS[0] = 255;
        }

        if (endAlpha < 0)
        {
            entry->tempS[1] = 0;
        }
        else if (endAlpha <= 255)
        {
            entry->tempS[1] = endAlpha;
        }
        else
        {
            entry->tempS[1] = 255;
        }

        fairy->materialEvtColor.a = (u8) entry->tempS[0];
        fairyUpdateAnimPose(fairy);
        EVT_TIME(entry, 0x190) = entry->lifetime;
    }

    ret = EVT_RET_BLOCK_WEAK;
    elapsed = (s32) OSTicksToMilliseconds((u64) (s64) ((s32) entry->lifetime - (s32) EVT_TIME(entry, 0x190)));
    if (elapsed < msec)
    {
        alpha = (s32) intplGetValue(0, (f32) entry->tempS[0], (f32) entry->tempS[1], elapsed, msec);
    }
    else
    {
        alpha = (u8) entry->tempS[1];
        ret = EVT_RET_CONTINUE;
    }
    fairySetMaterialEvtAlpha(fairy, (u8) alpha);
    return ret;
}

s32 func_800e86dc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    const char * animName = (const char *) evtGetValue(entry, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairySetAnim(fairy, animName);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e8748(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (fairy->flag2 & 2)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return func_8011ea48(fairy) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_800e87ac(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    FairyAnimChangeHandler * handler = (FairyAnimChangeHandler *) evtGetValue(entry, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    fairy->animChangeHandler = handler;
    return EVT_RET_CONTINUE;
}

s32 func_800e8824(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    func_800698ac(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

}
