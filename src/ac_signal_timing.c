#include <common.h>
#include <msl/string.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ s32 btn;
} SignalEntry;
SIZE_ASSERT(SignalEntry, 0x8)

typedef struct
{
/* 0x00 */ s32 flags;
/* 0x04 */ s32 state;
/* 0x08 */ s32 timer;
/* 0x0C */ s32 numCount;
/* 0x10 */ s32 numButton;
/* 0x14 */ s32 hitCount;
/* 0x18 */ s32 curIdx;
/* 0x1C */ SignalEntry entries[1];
} SignalTimingWork;
SIZE_ASSERT(SignalTimingWork, 0x24)

void func_80022b34(AcEntry * entry);
void func_80022e6c(AcEntry * entry);
void func_8002309c(AcEntry * entry);
void func_800230ac(s8 camId, AcEntry * entry);

void func_80022b34(AcEntry * entry)
{
    s32 stickTbl[4] = { 2, 1, 8, 4 };
    s32 numCount;
    s32 numButton;
    s32 numTiming;
    u32 size;
    SignalTimingWork * work;
    SignalEntry * e;
    s32 i;
    s32 j;

    entry->results = 0;
    s32 flags = 0;
    switch (entry->type)
    {
        case 2:
            numCount = 2;
            numButton = 3;
            break;

        case 3:
        default:
            numCount = 3;
            numButton = 1;
            flags = 3;
            break;
    }

    if (!((u32)numButton < (sizeof(stickTbl) / sizeof(stickTbl[0]))))
    {
        __assert("ac_signal_timing.c", 0xa6, "numButton < (sizeof(stickTbl)/sizeof(stickTbl[0]))");
    }

    numTiming = numCount + numButton;
    if (!(numTiming > 0))
    {
        __assert("ac_signal_timing.c", 0x3f, "numTiming > 0");
    }

    size = (u32)(sizeof(SignalTimingWork) + (numTiming - 1) * sizeof(SignalEntry));
    entry->acDefEntry = __memAlloc(HEAP_MAP, size);
    work = (SignalTimingWork *)entry->acDefEntry;
    memset(work, 0, size);
    work->state = 0;
    work->flags = flags;
    work->numCount = numCount;
    work->numButton = numButton;
    work->curIdx = -1;

    for (i = 0; i < 32; i++)
    {
        s32 a = irand(3);
        s32 b = irand(3);
        s32 tmp = stickTbl[a];
        stickTbl[a] = stickTbl[b];
        stickTbl[b] = tmp;
    }

    if (work->numButton > 1)
    {
        for (j = 0; j < 3; j++)
        {
            if (stickTbl[j] == 4 && stickTbl[j + 1] == 8)
            {
                stickTbl[j] = 8;
                stickTbl[j + 1] = 4;
            }
        }
    }

    e = work->entries;
    for (i = 0; i < numCount; i++, e++)
    {
        e->btn = -1;
    }

    for (i = 0; i < numButton; i++, e++)
    {
        e->btn = stickTbl[i];
    }
}

void func_80022e6c(AcEntry * entry)
{
    SignalTimingWork * work = (SignalTimingWork *)entry->acDefEntry;

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            break;

        case 10:
            work->timer++;
            if (work->curIdx < 0)
            {
                if (work->timer > 40)
                {
                    work->curIdx = 0;
                    work->timer = 0;
                    ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_COUNT_DOWN1");
                }
            }
            else
            {
                SignalEntry * e = &work->entries[work->curIdx];
                if (work->timer > 40)
                {
                    if (!(e->flags & 1))
                    {
                        e->flags |= 1;
                        if (e->btn != -1)
                        {
                            ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_NG1");
                        }
                    }

                    if (work->curIdx < work->numCount - 1)
                    {
                        ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_COUNT_DOWN1");
                    }
                    else if (work->curIdx < work->numCount + work->numButton - 1)
                    {
                        ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAUGE_MOVE1");
                    }

                    work->curIdx++;
                    work->timer = 0;
                    if (work->curIdx >= work->numCount + work->numButton)
                    {
                        work->curIdx = work->numCount + work->numButton;
                        work->state = 11;
                    }
                }
                else if (e->btn != -1 && !(e->flags & 1))
                {
                    if (wpadGetButtonsHeld(0) & e->btn)
                    {
                        e->flags |= 1;
                        if (work->timer < 16)
                        {
                            e->flags |= 2;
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
            break;

        case 11:
            work->timer++;
            if (work->timer > 10)
            {
                work->state = 20;
            }
            break;

        case 20:
            entry->results = work->hitCount + 2;
            work->state++;
            break;

        case 21:
            break;
    }
}

void func_8002309c(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_800230ac(s8 camId, AcEntry * entry)
{
    (void)camId;
    SignalTimingWork * work = (SignalTimingWork *)entry->acDefEntry;
    f32 rot;
    f32 baseY = 15.0f;
    Mtx34 numMtx;
    Vec3 pos;
    SignalEntry * e;
    s32 iconId;
    s32 i;
    s32 ebtn;
    s32 count = 5;

    if (work->numButton != 1)
    {
        count = (work->numButton - 2) * 4 + 6;
    }
    if (work->numCount > 0)
    {
        count += work->numCount * 4 - 1;
    }

    ((void (*)(s32, f32, f32, u8))func_80040dac)(count, 0.0f, baseY, entry->unknown_0x20[3]);

    pos.x = 0.5f * (-16.0f * (f32)count) + 15.0f;
    pos.y = 12.0f + baseY;
    pos.z = 0.0f;

    e = work->entries;
    for (i = 0; i < work->numCount; i++, e++)
    {
        if (i <= work->curIdx)
        {
            iconDispGxAlpha(1.0f, &pos, 0x4010, (u16)(i + 0x18), entry->unknown_0x20[3]);
        }
        else
        {
            iconDispGxAlpha(0.5f, &pos, 0x4010, 0x17, entry->unknown_0x20[3]);
        }
        pos.x += 50.0f;
    }

    pos.x += 5.0f;

    for (i = 0; i < work->numButton; i++, e++)
    {
        s32 showMark;
        s32 showArrow;
        s32 disp;
        f32 scale;

        if (!(work->flags & 1))
        {
            disp = 1;
            showArrow = 1;
            if (work->curIdx == work->numCount + i - 1 && work->timer >= 35)
            {
                showArrow = 0;
            }
            if (work->curIdx == work->numCount + i && work->timer < 16)
            {
                scale = 0.8f;
            }
            else
            {
                scale = 0.6f;
            }
            ebtn = e->btn;
            iconId = showArrow ? 8 : 7;
            switch (ebtn)
            {
                case 2:
                    rot = 0.0f;
                    break;
                case 4:
                    rot = 270.0f;
                    break;
                case 1:
                    rot = 180.0f;
                    break;
                case 8:
                    rot = 90.0f;
                    break;
            }
        }
        else
        {
            disp = 1;
            if (work->curIdx < work->numCount)
            {
                if (i > 0)
                {
                    disp = 0;
                }
            }
            else if (work->curIdx < work->numCount + i - 1)
            {
                disp = 0;
            }

            showArrow = 1;
            showMark = 1;
            if (work->curIdx == work->numCount + i - 1)
            {
                if (work->timer >= 35)
                {
                    showArrow = 0;
                }
                if (work->timer >= 20)
                {
                    showMark = 0;
                }
            }
            else if (work->curIdx >= work->numCount + i)
            {
                showMark = 0;
            }

            scale = 0.8f;
            if (showMark)
            {
                iconId = 0x1f;
            }
            else
            {
                ebtn = e->btn;
                iconId = showArrow ? 8 : 7;
                switch (ebtn)
                {
                    case 2:
                        rot = 0.0f;
                        break;
                    case 4:
                        rot = 270.0f;
                        break;
                    case 1:
                        rot = 180.0f;
                        break;
                    case 8:
                        rot = 90.0f;
                        break;
                }
            }
        }

        if (disp)
        {
            Mtx34 mtx1;
            Mtx34 mtx2;
            Mtx34 mtx3;

            PSMTXTrans(mtx1, pos.x, pos.y, pos.z);
            PSMTXScale(mtx2, 0.6f, 0.6f, 0.6f);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
            iconDispGxCol(mtx1, 0x4010, 9, (GXColor){ 255, 255, 255, entry->unknown_0x20[3] });

            PSMTXScale(mtx2, scale, scale, scale);
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx3, 'z', 0.017453292f * rot);
            PSMTXTrans(mtx1, 0.0f, 30.0f, 0.0f);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx2);
            PSMTXTrans(mtx1, pos.x, pos.y, pos.z);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);
            iconDispGxCol(mtx1, 0x4010, (u16)iconId, (GXColor){ 255, 255, 255, entry->unknown_0x20[3] });
        }

        if (work->numCount + i <= work->curIdx)
        {
            u16 resIcon;
            if (e->flags & 2)
            {
                resIcon = 0x1d;
            }
            else if (e->flags & 1)
            {
                resIcon = 0x1e;
            }
            else
            {
                resIcon = 0x1b6;
            }

            if (resIcon != 0x1b6)
            {
                Vec3 rPos;
                rPos.x = pos.x;
                rPos.y = pos.y;
                rPos.z = pos.z;
                if (resIcon == 0x1d)
                {
                    rPos.y -= 20.0f;
                }
                else
                {
                    rPos.y -= 40.0f;
                }
                iconDispGxAlpha(0.7f, &rPos, 0x10, resIcon, entry->unknown_0x20[3]);
            }
        }

        pos.x += 60.0f;
    }

    if (!(work->flags & 2))
    {
        PSMTXTrans(numMtx, 0.5f * (16.0f * (f32)count) + 30.0f, baseY, 0.0f);
        ((void (*)(Mtx34, s32, s32, s32, GXColor, s32))iconNumberDispGx)(
            numMtx, work->hitCount, 4, 0, (GXColor){ 255, 255, 255, entry->unknown_0x20[3] }, 0);
    }
}

}
