#include <common.h>
#include <msl/string.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 holdTime;
/* 0x0C */ s32 up;
/* 0x10 */ f32 gauge;
/* 0x14 */ s32 sfxId;
} TimingHoldWork;
SIZE_ASSERT(TimingHoldWork, 0x18)

typedef struct
{
/* 0x0 */ s32 time;
/* 0x4 */ f32 val;
/* 0x8 */ s32 up;
} HoldCurveEntry;
SIZE_ASSERT(HoldCurveEntry, 0xc)

static HoldCurveEntry lbl_803f5f00[5] = {
    { 0, 0.0f, 1 },
    { 20, 1.0f, 1 },
    { 40, 1.0f, 1 },
    { 80, 0.0f, 0 },
    { -1, -1.0f, 0 },
};

void func_80024da4(AcEntry * entry);
void func_80024e00(AcEntry * entry);
void func_8002506c(AcEntry * entry);
void func_8002507c(s8 camId, AcEntry * entry);

void func_80024da4(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(TimingHoldWork));
    TimingHoldWork * work = (TimingHoldWork *)entry->acDefEntry;
    memset(work, 0, sizeof(TimingHoldWork));
    work->state = 0;
}

void func_80024e00(AcEntry * entry)
{
    TimingHoldWork * work = (TimingHoldWork *)entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state++;
            break;

        case 1:
            if (++work->timer > 30)
            {
                work->timer = 0;
                work->state = 10;
                work->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAGE_UP_LP1");
            }
            break;

        case 10:
        {
            if (++work->timer > 300)
            {
                work->state = 20;
                break;
            }

            if (wpadGetButtonsPressed(0) & 0x100)
            {
                work->holdTime = 0;
            }
            else if (wpadGetButtonsHeld(0) & 0x100)
            {
                work->holdTime++;
            }
            else
            {
                work->holdTime = 0;
            }

            HoldCurveEntry * p = lbl_803f5f00;
            f32 delta = -0.41f;
            while (work->holdTime > p->time)
            {
                p++;
                if (p->time < 0)
                {
                    break;
                }
            }

            if (p->time <= 0)
            {
                work->up = 1;
            }
            else
            {
                work->up = p->up;
                s32 t = p[-1].time;
                delta += intplGetValue(0, p[-1].val, p->val, work->holdTime - t,
                                       p->time - t);
            }

            work->gauge += delta;
            if (work->gauge < 0.0f)
            {
                work->gauge = 0.0f;
            }
            if (work->gauge > 100.0f)
            {
                work->gauge = 100.0f;
            }

            ((void (*)(s32, s16))spsndSFX_pit)(work->sfxId, (s16)(4096.0f * work->gauge / 100.0f));
            break;
        }

        case 20:
        {
            f32 ratio = work->gauge / 100.0f;
            if (ratio < 0.25)
            {
                entry->results = 2;
            }
            else if (ratio < 0.5f)
            {
                entry->results = 3;
            }
            else if (ratio < 0.75f)
            {
                entry->results = 4;
            }
            else if (ratio < 1.0f)
            {
                entry->results = 5;
            }
            else
            {
                entry->results = 6;
            }
            spsndSFXOff(work->sfxId);
            work->state++;
            break;
        }

        case 21:
            break;
    }
}

void func_8002506c(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_8002507c(s8 camId, AcEntry * entry)
{
    (void)camId;
    TimingHoldWork * work = (TimingHoldWork *)entry->acDefEntry;
    ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, u8, f32))func_8003f934)(
        0, 4, 0.0f, 0.0f, work->gauge / 100.0f, 25.0f, 50.0f, 75.0f, entry->unknown_0x20[3], 1.0f);

    u16 iconId1 = (u16)(work->up != 0 ? 4 : 3);
    Vec3 pos;
    pos.x = 0.0f;
    pos.y = 48.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x10, iconId1, entry->unknown_0x20[3]);

    s32 iconId = 0x17;
    if (work->up != 0)
    {
        iconId = 0x1b;
    }
    pos.x = 130.0f;
    pos.y = 20.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x4010, iconId, entry->unknown_0x20[3]);
}

}
