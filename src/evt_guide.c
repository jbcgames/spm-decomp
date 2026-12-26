#include <common.h>
#define PSVECDistance _hdr_PSVECDistance
#include <wii/mtx.h>
#undef PSVECDistance
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

typedef struct
{
    /* 0x00 */ u16 flag0;
    /* 0x02 */ u8 flag2;
    /* 0x03 */ u8 flag3;
    /* 0x04 */ u8 unk04[4];
    /* 0x08 */ s32 animPoseId;
    /* 0x0C */ u8 unk0c[4];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 unk14[0x20 - 0x14];
    /* 0x20 */ s32 runMode;
    /* 0x24 */ u8 unk24[0x40 - 0x24];
    /* 0x40 */ Vec3 pos;
    /* 0x4C */ u8 unk4c[0x64 - 0x4c];
    /* 0x64 */ Vec3 unk64;
    /* 0x70 */ u8 unk70[0x78 - 0x70];
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 dir;
    /* 0x80 */ f32 unk80;
} GuideWork;

GuideWork * guideGetWork(void);
s32 func_80121d84(void);
f32 func_801504e8(f32 angle);
f32 func_80150688(f32 angle);
f32 marioGameGetSpeedScale(void);
f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
void guideEnterRunMode5(Vec3 * dir, f32 speed, f32 frames);
void guideSetAnim(s32 anim);
void guideEnterRunMode1(void);
void guideEnterRunMode2(void);
void func_80121ba4(Vec3 * out);
void func_80121bc8(void);
void guideEnterRunMode(s32 mode);
s32 guideCanSearch(void);

s32 evt_guide_set_pos(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_get_pos(EvtEntry * entry, bool isFirstCall);
s32 func_800e9ce8(EvtEntry * entry, bool isFirstCall);
s32 func_800e9da4(EvtEntry * entry, bool isFirstCall);
s32 func_800e9ddc(EvtEntry * entry, bool isFirstCall);
s32 func_800e9e14(EvtEntry * entry, bool isFirstCall);
s32 func_800e9ff8(EvtEntry * entry, bool isFirstCall);
s32 func_800ea05c(EvtEntry * entry, bool isFirstCall);
s32 func_800ea0a8(EvtEntry * entry, bool isFirstCall);
s32 func_800ea25c(EvtEntry * entry, bool isFirstCall);
s32 func_800ea3ec(EvtEntry * entry, bool isFirstCall);
s32 func_800ea584(EvtEntry * entry, bool isFirstCall);
s32 func_800ea718(EvtEntry * entry, bool isFirstCall);
s32 func_800ea748(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_enter_run_mode_1(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_enter_runmode_2(EvtEntry * entry, bool isFirstCall);
s32 func_800ea7e8(EvtEntry * entry, bool isFirstCall);
s32 func_800ea858(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_flag2_onoff(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_flag0_onoff(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_check_flag0(EvtEntry * entry, bool isFirstCall);
s32 func_800ea9f4(EvtEntry * entry, bool isFirstCall);
s32 evt_guide_get_can_search(EvtEntry * entry, bool isFirstCall);
s32 func_800eaadc(EvtEntry * entry, bool isFirstCall);

s32 evt_guide_set_pos(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    GuideWork * wp = guideGetWork();
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_get_pos(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    GuideWork * wp = guideGetWork();
    evtSetFloat(entry, args[0], wp->pos.x);
    evtSetFloat(entry, args[1], wp->pos.y);
    evtSetFloat(entry, args[2], wp->pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_800e9ce8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    GuideWork * wp = guideGetWork();
    Vec3 pos = { x, y, z };
    wp->unk64 = pos;
    return EVT_RET_CONTINUE;
}

s32 func_800e9da4(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    GuideWork * wp = guideGetWork();
    wp->unk78 = 270.0f;
    wp->dir = 0.0f;
    wp->unk80 = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_800e9ddc(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    GuideWork * wp = guideGetWork();
    wp->unk78 = 90.0f;
    wp->dir = 180.0f;
    wp->unk80 = 180.0f;
    return EVT_RET_CONTINUE;
}

s32 func_800e9e14(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 angle = evtGetFloat(entry, args[0]);
    s32 msec = evtGetValue(entry, args[1]);
    GuideWork * wp = guideGetWork();
    f32 frames = (60.0f * msec) / 1000.0f;
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        *(f32 *) &entry->tempS[0] = wp->dir;
        *(f32 *) &entry->tempS[1] = 0.0f;
        if (frames <= 0.0f)
        {
            wp->dir = func_801504e8(270.0f - angle);
            wp->unk80 = wp->dir;
            wp->unk78 = func_80150688(wp->unk80);
            return EVT_RET_CONTINUE;
        }
    }

    s32 ret = EVT_RET_BLOCK_WEAK;
    f32 target = func_801504e8(270.0f - angle);
    f32 step = ((target - *(f32 *) &entry->tempS[0]) / frames) * marioGameGetSpeedScale();
    wp->dir = func_801504e8(wp->dir + step);
    *(f32 *) &entry->tempS[1] += marioGameGetSpeedScale();
    if (*(f32 *) &entry->tempS[1] >= frames)
    {
        wp->dir = target;
        ret = EVT_RET_CONTINUE;
    }
    else if (0.0f == step || (step > 0.0f && wp->dir >= target) || (step < 0.0f && wp->dir <= target))
    {
        wp->dir = target;
    }
    wp->unk80 = wp->dir;
    wp->unk78 = func_80150688(wp->dir);
    return ret;
}

s32 func_800e9ff8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 angle = evtGetFloat(entry, args[0]);
    GuideWork * wp = guideGetWork();
    wp->dir = reviseAngle(angle);
    wp->unk80 = wp->dir;
    return EVT_RET_CONTINUE;
}

s32 func_800ea05c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    GuideWork * wp = guideGetWork();
    evtSetFloat(entry, args[0], wp->dir);
    return EVT_RET_CONTINUE;
}

s32 func_800ea0a8(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    s32 msec = evtGetValue(entry, args[2]);
    GuideWork * wp = guideGetWork();
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        f32 frames = (60.0f * msec) / 1000.0f;
        f32 dist = distABf(wp->pos.x, wp->pos.z, x, z);
        f32 angle = angleABf(wp->pos.x, wp->pos.z, x, z);
        Vec3 dir = { 0.0f, 0.0f, 0.0f };
        f32 rad = 0.01745329238474369f * angle;
        dir.x = sinf(rad);
        dir.z = -cosf(rad);
        SPM_ASSERT_(0xe0, msec > 0, "GUIDE_MOVE_POS() の時間がおかしい");
        guideEnterRunMode5(&dir, frames, dist / frames);
    }

    if (wp->runMode == 5)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ea25c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    f32 speed = evtGetFloat(entry, args[2]);
    GuideWork * wp = guideGetWork();
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        f32 dist = distABf(wp->pos.x, wp->pos.z, x, z);
        f32 angle = angleABf(wp->pos.x, wp->pos.z, x, z);
        f32 rad = 0.01745329238474369f * angle;
        f32 v = speed / 60.0f;
        Vec3 dir = { 0.0f, 0.0f, 0.0f };
        dir.x = sinf(rad);
        dir.z = -cosf(rad);
        if (!(v > 0.0f))
        {
            __assert2(__FILE__, 0xfe, "v > 0.0f", "GUIDE_MOVE_POS2() の速度がおかしい");
        }
        guideEnterRunMode5(&dir, dist / v, v);
    }

    if (wp->runMode == 5)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ea3ec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    s32 msec = evtGetValue(entry, args[3]);
    GuideWork * wp = guideGetWork();
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        f32 frames = (60.0f * msec) / 1000.0f;
        Vec3 target = { x, y, z };
        SPM_ASSERT_(0x11c, msec > 0, "GUIDE_FLY_POS() の時間がおかしい");
        f32 dist = PSVECDistance(&wp->pos, &target);
        f32 zero = 0.0f;
        if (dist == zero)
        {
            return EVT_RET_CONTINUE;
        }
        Vec3 dir;
        PSVECSubtract(&target, &wp->pos, &dir);
        PSVECNormalize(&dir, &dir);
        guideEnterRunMode5(&dir, frames, dist / frames);
    }

    if (wp->runMode == 5)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ea584(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    f32 speed = evtGetFloat(entry, args[3]);
    GuideWork * wp = guideGetWork();
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }

    if (isFirstCall)
    {
        f32 v = speed / 60.0f;
        Vec3 target = { x, y, z };
        if (!(v > 0.0f))
        {
            __assert2(__FILE__, 0x143, "v > 0.0f", "GUIDE_FLY_POS2() の速度がおかしい");
        }
        f32 dist = PSVECDistance(&wp->pos, &target);
        f32 zero = 0.0f;
        if (dist == zero)
        {
            return EVT_RET_CONTINUE;
        }
        Vec3 dir;
        PSVECSubtract(&target, &wp->pos, &dir);
        PSVECNormalize(&dir, &dir);
        guideEnterRunMode5(&dir, dist / v, v);
    }

    if (wp->runMode == 5)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ea718(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    guideSetAnim(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800ea748(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    GuideWork * wp = guideGetWork();
    if (wp->flag3 & 2)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    if (animPoseGetLoopTimes(wp->animPoseId) >= 1.0f)
    {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_guide_enter_run_mode_1(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    guideEnterRunMode1();
    return EVT_RET_CONTINUE;
}

s32 evt_guide_enter_runmode_2(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    guideEnterRunMode2();
    return EVT_RET_CONTINUE;
}

s32 func_800ea7e8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    Vec3 pos;
    func_80121ba4(&pos);
    evtSetFloat(entry, args[0], pos.x);
    evtSetFloat(entry, args[1], pos.y);
    evtSetFloat(entry, args[2], pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_800ea858(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    func_80121bc8();
    return EVT_RET_CONTINUE;
}

s32 evt_guide_flag2_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    u32 mask = (u32) evtGetValue(entry, args[1]);
    GuideWork * wp = guideGetWork();
    if (wp == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (on != 0)
    {
        wp->flag2 |= mask;
    }
    else
    {
        wp->flag2 &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_guide_flag0_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    u32 mask = (u32) evtGetValue(entry, args[1]);
    GuideWork * wp = guideGetWork();
    if (on != 0)
    {
        wp->flag0 |= mask;
    }
    else
    {
        wp->flag0 &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_guide_check_flag0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    u32 mask = (u32) evtGetValue(entry, args[0]);
    GuideWork * wp = guideGetWork();
    evtSetValue(entry, args[1], (wp->flag0 & mask) != 0);
    return EVT_RET_CONTINUE;
}

s32 func_800ea9f4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    GuideWork * wp = guideGetWork();
    if (func_80121d84() == 0)
    {
        return EVT_RET_CONTINUE;
    }
    if (on != 0)
    {
        wp->flag0 |= 0x100;
        if (wp->runMode == 2)
        {
            guideEnterRunMode(1);
        }
    }
    else
    {
        wp->flag0 &= ~0x100;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_guide_get_can_search(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], guideCanSearch() != 0);
    return EVT_RET_CONTINUE;
}

s32 func_800eaadc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    guideGetWork()->unk10 = val;
    return EVT_RET_CONTINUE;
}

}
