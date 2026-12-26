#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>

extern "C" {

void func_800bdce4(s32, f32, f32, f32);

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ f32 gauge;
/* 0x0C */ f32 angle;
/* 0x10 */ f32 sinVal;
/* 0x14 */ f32 curSpeed;
/* 0x18 */ f32 startSpeed;
/* 0x1C */ s32 interpTimer;
/* 0x20 */ s32 pressedThisWindow;
/* 0x24 */ s32 inZone;
/* 0x28 */ s32 sfxId;
} CraneTimingWork;
SIZE_ASSERT(CraneTimingWork, 0x2c)

void func_80022510(AcEntry * entry);
void func_80022590(AcEntry * entry);
void func_80022984(AcEntry * entry);
void func_80022994(s8 camId, AcEntry * entry);

void func_80022510(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(CraneTimingWork));
    CraneTimingWork * work = (CraneTimingWork *)entry->acDefEntry;
    memset(work, 0, sizeof(CraneTimingWork));
    work->state = 0;
    work->angle = 270.0f;
    {
        f32 s = sinf(0.01745329238474369f * work->angle);
        work->sinVal = 100.0f * s;
    }
}

void func_80022590(AcEntry * entry)
{
    CraneTimingWork * work = (CraneTimingWork *)entry->acDefEntry;
    f32 targetSpeed;
    f32 prevAngle;
    f32 angleThresh;

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
            work->timer++;
            if (work->timer > 600)
            {
                work->state = 20;
                break;
            }

            if (work->gauge < 25.0f)
            {
                targetSpeed = 4.0f;
            }
            else if (work->gauge < 50.0f)
            {
                targetSpeed = 4.5f;
            }
            else if (work->gauge < 75.0f)
            {
                targetSpeed = 5.0f;
            }
            else
            {
                targetSpeed = 5.5f;
            }

            if (work->curSpeed != targetSpeed)
            {
                work->interpTimer++;
                if (work->interpTimer >= 10)
                {
                    work->curSpeed = targetSpeed;
                    work->startSpeed = targetSpeed;
                    work->interpTimer = 0;
                }
                else
                {
                    work->curSpeed = intplGetValue(0, work->startSpeed, targetSpeed, work->interpTimer, 10);
                }
            }

            prevAngle = work->angle;
            work->angle = reviseAngle(work->angle + work->curSpeed);
            work->sinVal = sinf(0.01745329238474369f * work->angle) * 100.0f;

            if (targetSpeed < 5.0f)
            {
                angleThresh = 5.0f;
            }
            else if (targetSpeed < 6.0f)
            {
                angleThresh = 2.0f;
            }
            else
            {
                angleThresh = 0.0f;
            }

            if ((prevAngle < 90.0f + angleThresh && work->angle >= 90.0f + angleThresh) ||
                (prevAngle < 270.0f + angleThresh && work->angle >= 270.0f + angleThresh))
            {
                ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAUGE_MOVE1");
            }

            {
                s32 prevInZone = work->inZone;
                if (fabsf(-work->sinVal) < 40.0f)
                {
                    work->inZone = 1;
                }
                else
                {
                    work->inZone = 0;
                    if (prevInZone)
                    {
                        work->pressedThisWindow = 0;
                    }
                }
            }

            if ((wpadGetButtonsPressed(0) & 0x100) && !work->pressedThisWindow)
            {
                if (work->inZone)
                {
                    if (work->gauge < 25.0f)
                    {
                        work->gauge += 13.5f;
                    }
                    else if (work->gauge < 50.0f)
                    {
                        work->gauge += 9.0f;
                    }
                    else if (work->gauge < 75.0f)
                    {
                        work->gauge += 6.75f;
                    }
                    else
                    {
                        work->gauge += 5.4f;
                    }
                    if (work->gauge > 100.0f)
                    {
                        work->gauge = 100.0f;
                    }
                    ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_OK1");
                    ((void (*)(s32, f32, f32, f32))func_800bdce4)(0, 0.0f, 80.0f, 0.0f);
                }
                else
                {
                    ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_NG1");
                }
                work->pressedThisWindow = 1;
            }

            work->gauge -= 0.06666667f;
            if (work->gauge < 0.0f)
            {
                work->gauge = 0.0f;
            }

            ((void (*)(s32, s16))spsndSFX_pit)(work->sfxId, (s16)(4096.0f * work->gauge / 100.0f));
            break;

        case 20:
            ((void (*)(s32))spsndSFXOff)(work->sfxId);
            if (work->gauge < 25.0f)
            {
                entry->results = 2;
            }
            else if (work->gauge < 50.0f)
            {
                entry->results = 3;
            }
            else if (work->gauge < 75.0f)
            {
                entry->results = 4;
            }
            else if (work->gauge < 100.0f)
            {
                entry->results = 5;
            }
            else
            {
                entry->results = 6;
            }
            work->state++;
            break;

        case 21:
            break;
    }
}

void func_80022984(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_80022994(s8 camId, AcEntry * entry)
{
    (void)camId;
    CraneTimingWork * work = (CraneTimingWork *)entry->acDefEntry;
    Vec3 pos;
    Vec3 basePos;
    const f32 xOff[4] = { -20.0f, 20.0f, -20.0f, 20.0f };
    const u16 iconId[4] = { 0, 4, 8, 12 };
    s32 i;

    ((void (*)(s32, s32, u8, f32, f32, f32, f32, f32, f32, f32))func_8003f934)(
        0, 4, entry->unknown_0x20[3], 0.0f, 0.0f, work->gauge / 100.0f, 25.0f, 50.0f, 75.0f, 1.0f);

    pos.x = 0.0f;
    pos.y = 60.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(0.8f, &pos, 0x10, work->inZone ? 0x1b : 0x17, entry->unknown_0x20[3]);

    basePos.x = work->sinVal;
    basePos.y = 80.0f;
    basePos.z = 0.0f;
    for (i = 0; i < 4; i++)
    {
        pos.x = basePos.x + xOff[i];
        pos.y = basePos.y;
        pos.z = basePos.z;
        iconDispGxAlpha(1.0f, &pos, (u16)(iconId[i] | 0x10), 0x20, entry->unknown_0x20[3]);
    }
}

}
