#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 flags;
/* 0x04 */ s32 frame;
} ShakeTarget;
SIZE_ASSERT(ShakeTarget, 0x8)

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ f32 timer;
/* 0x08 */ s32 interval;
/* 0x0C */ f32 gauge;
/* 0x10 */ s32 hitCount;
/* 0x14 */ s32 targetIdx;
/* 0x18 */ ShakeTarget targets[4];
/* 0x38 */ s32 sfxId;
/* 0x3C */ s32 dir[3];
} ShakeTimingWork;
SIZE_ASSERT(ShakeTimingWork, 0x48)

void func_8001da88(AcEntry * entry);
void func_8001db20(AcEntry * entry);
void func_8001df28(AcEntry * entry);
void func_8001df38(s8 camId, AcEntry * entry);

void func_8001da88(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(ShakeTimingWork));
    ShakeTimingWork * work = (ShakeTimingWork *)entry->acDefEntry;
    memset(work, 0, sizeof(ShakeTimingWork));
    work->state = 0;
    static const s32 frames[4] = { 69, 138, 207, 278 };
    for (s32 i = 0; i < 4; i++)
    {
        work->targets[i].frame = frames[i];
    }
    work->interval = (work->targets[1].frame - 24) - (work->targets[0].frame + 24);
    for (s32 i = 0; i < 3; i++)
    {
        work->dir[i] = 1;
    }
}

void func_8001db20(AcEntry * entry)
{
    ShakeTimingWork * work = (ShakeTimingWork *)entry->acDefEntry;
    WpadWork * wp = wpadGetWork();

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
            work->timer += 1.5f;
            if (work->timer > 302.0f)
            {
                work->targetIdx = 4;
                work->state++;
            }
            else
            {
                ShakeTarget * t = &work->targets[work->targetIdx];
                if (work->timer > (f32)(t->frame + 24))
                {
                    if (!(t->flags & 1))
                    {
                        ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_NG1");
                    }
                    work->targetIdx++;
                }
                else
                {
                    BOOL inWindow = (work->timer >= (f32)(t->frame - 24));
                    if (!(t->flags & 1))
                    {
                        KPADStatus * status = wp->pastStatuses[0];
                        s32 shaken = 0;
                        if (status->extensionType <= 1)
                        {
                            Vec3 acc = { 0.0f, 0.0f, 0.0f };
                            s32 i;
                            for (i = 0; i < wp->kpadReadRet[0]; i++)
                            {
                                acc.x += status[i].acceleration.x;
                                acc.y += status[i].acceleration.y;
                                acc.z += status[i].acceleration.z;
                                acc.x *= 0.5f;
                                acc.y *= 0.5f;
                                acc.z *= 0.5f;
                            }

                            if (fabs(acc.x) > 1.0)
                            {
                                if (acc.x > 1.0f && work->dir[0] > 0)
                                {
                                    work->dir[0] = -work->dir[0];
                                    shaken = 1;
                                }
                                else if (acc.x < -1.0f && work->dir[0] < 0)
                                {
                                    work->dir[0] = -work->dir[0];
                                    shaken = 1;
                                }
                            }

                            if (fabs(acc.y) > 1.0)
                            {
                                if (acc.y > 1.0f && work->dir[1] > 0)
                                {
                                    work->dir[1] = -work->dir[1];
                                    shaken = 1;
                                }
                                else if (acc.y < -1.0f && work->dir[1] < 0)
                                {
                                    work->dir[1] = -work->dir[1];
                                    shaken = 1;
                                }
                            }

                            if (fabs(acc.z) > 1.0)
                            {
                                if (acc.z > 1.0f && work->dir[2] > 0)
                                {
                                    work->dir[2] = -work->dir[2];
                                    shaken = 1;
                                }
                                else if (acc.z < -1.0f && work->dir[2] < 0)
                                {
                                    work->dir[2] = -work->dir[2];
                                    shaken = 1;
                                }
                            }
                        }

                        if (shaken)
                        {
                            if (!(work->timer < (f32)((t->frame - 24) - (work->interval * 35) / 100)))
                            {
                                t->flags |= 1;
                                if (inWindow)
                                {
                                    t->flags |= 2;
                                    work->hitCount++;
                                    ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_OK1");
                                }
                                else
                                {
                                    ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_NG1");
                                }
                            }
                        }
                    }
                }
            }
            break;

        case 11:
            work->timer += 1.0f;
            if (work->timer > 312.0f)
            {
                work->state = 20;
            }
            break;

        case 20:
            ((void (*)(s32))spsndSFXOff)(work->sfxId);
            entry->results = work->hitCount + 3;
            work->state++;
            break;

        case 21:
            break;
    }
}

void func_8001df28(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_8001df38(s8 camId, AcEntry * entry)
{
    (void)camId;
    ShakeTimingWork * work = (ShakeTimingWork *)entry->acDefEntry;
    f32 targetGauge = work->timer / 278.0f;
    ShakeTarget * t;
    s32 i;
    s32 count;
    Mtx34 numMtx;
    Mtx34 transMtx;
    Mtx34 scaleMtx;

    if (targetGauge > 1.0f)
    {
        targetGauge = 1.0f;
    }

    if (work->gauge < targetGauge)
    {
        work->gauge += 0.01f;
        if (work->gauge > targetGauge)
        {
            work->gauge = targetGauge;
        }
    }
    else
    {
        work->gauge -= 0.01f;
        if (work->gauge < targetGauge)
        {
            work->gauge = targetGauge;
        }
    }

    ((void (*)(s32, s16))spsndSFX_pit)(work->sfxId, (s16)(4096.0f * work->gauge));

    ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, u8, f32))func_8003f934)(
        0, 4, 0.0f, 40.0f, work->gauge, 25.0f, 50.0f, 75.0f, entry->unknown_0x20[3], 1.5f);

    Vec3 pos;
    t = work->targets;
    for (i = 0; i < 4; i++, t++)
    {
        f32 diff = 0.0f;

        if ((f32)(t->frame - 24) < work->timer)
        {
            f32 tNorm = (work->timer - (f32)(t->frame - 24)) / 48.0f;
            if (tNorm < 0.0f)
            {
                tNorm = 0.0f;
            }
            if (tNorm > 1.0f)
            {
                tNorm = 1.0f;
            }
            diff = 3.0f * sinf(6.2831855f * (3.0f * tNorm));
        }

        pos.x = 278.0f * (-0.5f + (f32)t->frame / 278.0f);
        pos.y = 40.0f + diff;
        pos.z = 0.0f;
        PSMTXScale(scaleMtx, 0.5f, 1.0f, 1.0f);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
        iconDispGxCol(transMtx, 0x10, 0, (GXColor){ 255, 255, 255, entry->unknown_0x20[3] });
    }

    count = work->targetIdx;
    if (work->targets[count].flags & 1)
    {
        count++;
        if (count > 4)
        {
            count = 4;
        }
    }

    t = work->targets;
    for (i = 0; i < count; i++, t++)
    {
        u16 iconId = (u16)((t->flags & 2) ? 0x1d : 0x1e);
        pos.x = 278.0f * (-0.5f + (f32)t->frame / 278.0f);
        pos.y = 5.0f;
        pos.z = 0.0f;
        iconDispGxAlpha(0.7f, &pos, 0x10, iconId, entry->unknown_0x20[3]);
    }

    PSMTXTrans(numMtx, 182.0f, 40.0f, 0.0f);
    ((void (*)(Mtx34, s32, s32, s32, GXColor, s32))iconNumberDispGx)(
        numMtx, work->hitCount, 4, 0, (GXColor){ 255, 255, 255, entry->unknown_0x20[3] }, 0);
}

}
