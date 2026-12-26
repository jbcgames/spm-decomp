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

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 flashTimer;
/* 0x0C */ f32 angle;
/* 0x10 */ s32 hit;
} PendulumCraneWork;
SIZE_ASSERT(PendulumCraneWork, 0x14)

void func_8001e308(AcEntry * entry);
void func_8001e36c(AcEntry * entry);
void func_8001e5e0(AcEntry * entry);
void func_8001e5f0(s8 camId, AcEntry * entry);

void func_8001e308(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(PendulumCraneWork));
    PendulumCraneWork * work = (PendulumCraneWork *)entry->acDefEntry;
    memset(work, 0, sizeof(PendulumCraneWork));
    work->state = 0;
    work->angle = 265.0f;
}

void func_8001e36c(AcEntry * entry)
{
    PendulumCraneWork * work = (PendulumCraneWork *)entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            break;

        case 10:
            if (++work->timer >= 300)
            {
                work->hit = 0;
                work->state = 20;
            }
            else if (wpadGetButtonsPressed(0) & 0x100)
            {
                work->hit = 1;
                work->state = 20;
            }
            else
            {
                f32 prev = work->angle;
                work->angle = reviseAngle(5.0f + prev);
                if ((prev < 90.0f && work->angle >= 90.0f) ||
                    (prev < 270.0f && work->angle >= 270.0f))
                {
                    spsndSFXOn("SFX_I_AC_GAUGE_MOVE1");
                }
            }
            break;

        case 20:
            if (work->hit != 0)
            {
                work->timer = 0;
                work->flashTimer = 4;
                spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                work->state++;
            }
            else
            {
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->state = 30;
            }
            break;

        case 21:
            if (work->flashTimer > 0)
            {
                work->flashTimer--;
            }
            if (++work->timer >= 48)
            {
                work->state = 30;
            }
            break;

        case 30:
            if (work->hit != 0)
            {
                f32 val = 1.0f - fabsf(sinf(0.017453292f * work->angle));
                if (val < 0.25f)
                {
                    entry->results = 2;
                }
                else if (val < 0.4f)
                {
                    entry->results = 3;
                }
                else if (val < 0.55f)
                {
                    entry->results = 4;
                }
                else if (val < 0.7f)
                {
                    entry->results = 5;
                }
                else if (val < 0.85f)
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
                entry->results = 2;
            }
            work->state++;
            break;

        case 31:
            break;
    }
}

void func_8001e5e0(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_8001e5f0(s8 camId, AcEntry * entry)
{
    (void)camId;
    PendulumCraneWork * work = (PendulumCraneWork *)entry->acDefEntry;
    s32 flags = 0;
    if (work->flashTimer > 0)
    {
        flags |= 4;
    }
    ((void (*)(s32, f32, f32, f32, f32, f32, u8))func_8004077c)(
        flags, 0.0f, 0.0f, 30.0f, 60.0f, 90.0f, entry->unknown_0x20[3]);

    Vec3 pos;
    pos.x = 88.0f * sinf(0.017453292f * work->angle);
    pos.y = 30.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x10, 0x1c, entry->unknown_0x20[3]);
}

}
