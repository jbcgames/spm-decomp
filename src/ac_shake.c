#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#define func_8003f934 _hdr_func_8003f934
#include <spm/acdrv.h>
#undef func_8003f934
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ u16 pad;
/* 0x04 */ u32 unknown_0x4;
/* 0x08 */ s32 timer;
/* 0x0C */ f32 addGauge;
/* 0x10 */ f32 decay;
/* 0x14 */ f32 gauge;
/* 0x18 */ f32 dispGauge;
/* 0x1C */ f32 barSpeed;
/* 0x20 */ f32 barVal;
/* 0x24 */ s32 maxHits;
/* 0x28 */ s32 state;
/* 0x2C */ s32 dir[3];
/* 0x38 */ s32 sfxId;
} ShakeWork;
SIZE_ASSERT(ShakeWork, 0x3C)

void func_8003f934(s32 flags, s32 param_2, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, u8 alpha, f32 f7);
void func_802406a0(AcEntry * entry);
void func_80240884(AcEntry * entry);
void func_80240ef4(AcEntry * entry);
void func_80240f3c(s8 camId, AcEntry * entry);
BOOL func_802412d0(AcEntry * entry);
f32 func_802413fc(AcEntry * entry);

void func_802406a0(AcEntry * entry)
{
    ShakeWork * work;

    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(ShakeWork));
    work = (ShakeWork *)entry->acDefEntry;
    memset(work, 0, sizeof(ShakeWork));

    switch (entry->type)
    {
        case 9:
        case 10:
        case 11:
            work->maxHits = 0;
            work->timer = 30;
            work->addGauge = 10.0f / 3.0f;
            work->decay = 0.0f;
            work->barVal = 0.0f;
            work->flags |= 8;
            break;

        case 12:
            work->maxHits = 5;
            work->timer = 240;
            work->addGauge = 25.0f / 3.0f;
            work->decay = work->addGauge / 120.0f;
            work->barVal = 0.0f;
            break;

        case 13:
            work->maxHits = 4;
            work->timer = 240;
            work->addGauge = 6.25f;
            work->decay = work->addGauge / 120.0f;
            work->barVal = 0.0f;
            break;

        case 14:
            work->maxHits = 4;
            work->timer = 240;
            work->addGauge = 5.0f;
            work->decay = work->addGauge / 120.0f;
            work->barVal = 0.0f;
            break;

        case 15:
            work->maxHits = 6;
            work->timer = 300;
            work->addGauge = 25.0f / 6.0f;
            work->decay = work->addGauge / 120.0f;
            work->barVal = 0.0f;
            break;

        case 16:
            work->maxHits = 0;
            work->timer = 30;
            work->addGauge = 10.0f / 3.0f;
            work->decay = -work->addGauge / 120.0f;
            work->barVal = 0.0f;
            work->flags |= 8;
            break;
    }

    work->gauge = 0.0f;
    work->dispGauge = 0.0f;
    work->state = 0;
    work->dir[0] = 1;
    work->dir[1] = 1;
    work->dir[2] = 1;
}

void func_80240884(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *)entry->acDefEntry;
    WpadWork * wp = wpadGetWork();
    KPADStatus * status = wp->statuses[0];
    s32 shaken;
    s32 i;
    f32 step;

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAGE_UP_LP1");
            work->state = 10;
            break;

        case 10:
            shaken = 0;
            if (status->extensionType <= 1)
            {
                Vec3 acc = { 0.0f, 0.0f, 0.0f };
                for (i = 0; i < wp->kpadReadRet[0]; i++)
                {
                    acc.x += status[i].acceleration.x;
                    acc.y += status[i].acceleration.y;
                    acc.z += status[i].acceleration.z;
                    acc.x /= 2.0f;
                    acc.y /= 2.0f;
                    acc.z /= 2.0f;
                }

                if (entry->type == 15)
                {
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
                else
                {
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
            }

            if (!(work->flags & 4))
            {
                if (shaken)
                {
                    work->gauge += work->addGauge;
                }

                if (work->gauge >= 100.0f)
                {
                    work->gauge = 100.0f;
                    work->flags |= 4;
                    if (work->flags & 1)
                    {
                        work->flags |= 2;
                    }
                    else
                    {
                        work->state = 20;
                        break;
                    }
                }
                else
                {
                    work->gauge -= work->decay;
                    if (work->gauge < 0.0f)
                    {
                        work->gauge = 0.0f;
                    }
                }
            }
            else if (work->flags & 2)
            {
                work->gauge -= 1.5f * work->decay;
                if (work->gauge < 0.0f)
                {
                    work->gauge = 0.0f;
                    work->flags &= ~6;
                }
            }

            if (work->flags & 0x10)
            {
                work->barVal += work->barSpeed;
                if (work->barVal < 0.0f)
                {
                    work->barVal = 0.0f;
                    work->barSpeed *= -1.0f;
                }
                if (work->barVal > 100.0f)
                {
                    work->barVal = 100.0f;
                    work->barSpeed *= -1.0f;
                }
            }

            ((void (*)(s32, s16))spsndSFX_pit)(work->sfxId, (s16)((4096.0f * work->gauge) / 100.0f));

            if (work->flags & 8)
            {
                if (work->flags & 4)
                {
                    work->state = 20;
                }
            }
            else
            {
                if (--work->timer < 0)
                {
                    work->timer = 24;
                    work->state = 30;
                }
            }
            break;

        case 20:
            if (work->dispGauge < 1.0f)
            {
                break;
            }
            if (!(work->flags & 8))
            {
                work->timer = 60;
            }
            work->state = 30;
            break;

        case 30:
            if (--work->timer <= 0)
            {
                ((void (*)(s32))spsndSFXOff)(work->sfxId);
                work->sfxId = -1;

                if (work->gauge < work->barVal)
                {
                    entry->results = 2;
                }
                else if (work->maxHits < 1)
                {
                    entry->results = 3;
                }
                else if (entry->type == 15)
                {
                    step = 100.0f / (f32)work->maxHits;
                    if (work->gauge <= step)
                    {
                        entry->results = 2;
                    }
                    else if (work->gauge <= 2.0f * step)
                    {
                        entry->results = 3;
                    }
                    else if (work->gauge <= 3.0f * step)
                    {
                        entry->results = 4;
                    }
                    else if (work->gauge <= 4.0f * step)
                    {
                        entry->results = 5;
                    }
                    else if (work->gauge <= 5.0f * step)
                    {
                        entry->results = 6;
                    }
                    else
                    {
                        entry->results = 7;
                    }
                }
                else
                {
                    step = 100.0f / (f32)work->maxHits;
                    if (work->gauge <= step)
                    {
                        entry->results = 3;
                    }
                    else if (work->gauge <= 2.0f * step)
                    {
                        entry->results = 4;
                    }
                    else if (work->gauge <= 3.0f * step)
                    {
                        entry->results = 5;
                    }
                    else if (work->gauge <= 4.0f * step)
                    {
                        entry->results = 6;
                    }
                    else
                    {
                        entry->results = 7;
                    }
                }
                work->state++;
            }
            break;

        case 31:
            break;
    }
}

void func_80240ef4(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *)entry->acDefEntry;
    if ((u32)work->sfxId != 0xFFFFFFFFU)
    {
        ((void (*)(s32))spsndSFXOff)(work->sfxId);
    }
    __memFree(HEAP_MAP, work);
}

void func_80240f3c(s8 camId, AcEntry * entry)
{
    (void)camId;
    s32 off;
    s32 baseAlpha;
    ShakeWork * work = (ShakeWork *)entry->acDefEntry;
    s32 i;
    f32 target = work->gauge / 100.0f;
    s32 arg0 = 0;

    if (work->dispGauge <= target)
    {
        work->dispGauge += 0.01f;
        if (work->dispGauge > target)
        {
            work->dispGauge = target;
        }
    }
    else
    {
        work->dispGauge -= 0.01f;
        if (work->dispGauge < target)
        {
            work->dispGauge = target;
        }
    }

    if ((work->flags & 4) && work->dispGauge >= 1.0f)
    {
        arg0 |= 1;
    }
    if (work->flags & 2)
    {
        arg0 |= 2;
    }

    switch (work->maxHits)
    {
        case 0:
            func_8003f934(arg0, 0, 0.0f, 0.0f, work->dispGauge, 100.0f, 0.0f, 0.0f, entry->unknown_0x20[3], 1.0f);
            break;
        case 1:
            func_8003f934(arg0, 1, 0.0f, 0.0f, work->dispGauge, 100.0f, 0.0f, 0.0f, entry->unknown_0x20[3], 1.0f);
            break;
        case 2:
            func_8003f934(arg0, 2, 0.0f, 0.0f, work->dispGauge, 50.0f, 100.0f, 0.0f, entry->unknown_0x20[3], 1.0f);
            break;
        case 3:
            func_8003f934(arg0, 3, 0.0f, 0.0f, work->dispGauge, 33.0f, 66.0f, 100.0f, entry->unknown_0x20[3], 1.0f);
            break;
        case 4:
        default:
            func_8003f934(arg0, 4, 0.0f, 0.0f, work->dispGauge, 25.0f, 50.0f, 75.0f, entry->unknown_0x20[3], 1.0f);
            break;
    }

    for (i = 0, off = 0, baseAlpha = 55; i < 3; i++, off += 2, baseAlpha += 100)
    {
        Mtx34 transMtx;
        f32 wave = 20.0f * sinf((f32)(gp->frameCounter + off) / 2.0f);
        f32 y = 85.0f + wave;
        GXColor col = { 255, 255, 255, 0 };
        col.a = (u8)baseAlpha;
        PSMTXTrans(transMtx, 0.0f, y, 0.0f);

        if (entry->type == 15)
        {
            Mtx34 rotMtx;
            Mtx34 scaleMtx;
            PSMTXScale(scaleMtx, 0.9f, 0.9f, 0.9f);
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'z', 4.712389f);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(rotMtx, scaleMtx, rotMtx);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, transMtx);
        }

        col.a = (u8)((col.a * entry->unknown_0x20[3]) / 255);
        iconDispGxCol(transMtx, 0x4010, 0, col);
    }

    if (work->flags & 0x10)
    {
        Vec3 pos = { 0.0f, 0.0f, 0.0f };
        f32 ox = 0.0f;
        f32 width = 176.0f;
        pos.x = (ox - width / 2.0f) + (width * work->barVal) / 100.0f;
        pos.y = 25.0f + ox;
        iconDispGxAlpha(1.0f, &pos, 0x10, 0x1c, entry->unknown_0x20[3]);
    }
}

BOOL func_802412d0(AcEntry * entry)
{
    WpadWork * wp = wpadGetWork();
    KPADStatus * status = wp->statuses[0];
    Vec3 acc = { 0.0f, 0.0f, 0.0f };
    s32 i;

    for (i = 0; i < wp->kpadReadRet[0]; i++)
    {
        acc.x += status[i].acceleration.x;
        acc.y += status[i].acceleration.y;
        acc.z += status[i].acceleration.z;
        acc.x /= 2.0f;
        acc.y /= 2.0f;
        acc.z /= 2.0f;
    }

    switch (entry->type)
    {
        case 9:
        case 10:
        case 11:
        case 16:
            return 1;

        case 12:
        case 13:
        case 14:
            if (fabsf(acc.x) > 1.0f || fabsf(acc.y) > 1.0f || fabsf(acc.z) > 1.0f)
            {
                return 1;
            }
            break;

        case 15:
            if (fabsf(acc.z) > 1.0f)
            {
                return 1;
            }
            break;
    }

    return 0;
}

f32 func_802413fc(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *)entry->acDefEntry;
    return work->gauge;
}

}
