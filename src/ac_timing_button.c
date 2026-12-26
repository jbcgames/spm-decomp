#include <common.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void func_800bdce4(s32, f32, f32, f32);

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ u32 btnMask;
/* 0x08 */ s32 timer;
/* 0x0C */ f32 x;
/* 0x10 */ f32 y;
} TimingButtonSlot;
SIZE_ASSERT(TimingButtonSlot, 0x14)

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 level;
/* 0x0C */ s32 hitCount;
/* 0x10 */ f32 dispGauge;
/* 0x14 */ f32 gauge;
/* 0x18 */ TimingButtonSlot slots[3];
/* 0x54 */ s32 sfxId;
} TimingButtonWork;
SIZE_ASSERT(TimingButtonWork, 0x58)

static s32 lbl_803f5ec0[5] = { 1, 2, 2, 2, 2 };
static s32 lbl_803f5ed4[4] = { 40, 40, 35, 35 };

void func_800244e8(AcEntry * entry);
void func_80024b00(AcEntry * entry);
void func_80024b10(s8 camId, AcEntry * entry);

void func_800244e8(AcEntry * entry)
{
    s32 i;
    s32 toSpawn;
    TimingButtonWork * work = (TimingButtonWork *)entry->acDefEntry;

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
            work->timer++;
            if (work->timer >= 600)
            {
                work->state = 20;
                break;
            }

            work->level = 0;
            if (work->level < 1)
            {
                s32 emptyCount = 0;
                for (i = 0; i < 3; i++)
                {
                    if (work->slots[i].active == 0 && work->slots[i].timer == 0)
                    {
                        emptyCount++;
                    }
                }
                if (work->gauge >= 1.0f)
                {
                    emptyCount = 0;
                }
                if (emptyCount == 3)
                {
                    for (i = 0; i < lbl_803f5ec0[work->level]; i++)
                    {
                        s32 idx = irand(2);
                        if (work->slots[idx].active == 0)
                        {
                            work->slots[idx].active = 1;
                            work->slots[idx].timer = (s32)(1.5f * (f32)lbl_803f5ed4[work->level]);
                        }
                    }
                }
            }
            else if (work->timer % 10 == 0)
            {
                s32 usedCount = 0;
                for (i = 0; i < 3; i++)
                {
                    if (work->slots[i].active != 0)
                    {
                        usedCount++;
                    }
                    else if (work->slots[i].timer > 0)
                    {
                        usedCount++;
                    }
                }

                toSpawn = lbl_803f5ec0[0] - usedCount;
                if (work->level < 2 && toSpawn > 1)
                {
                    toSpawn = 1;
                }
                if (work->gauge >= 1.0f)
                {
                    toSpawn = 0;
                }
                if (toSpawn > 0)
                {
                    s32 r = irand(2);
                    for (i = 0; i < 3; i++)
                    {
                        TimingButtonSlot * s = &work->slots[(r + i) % 3];
                        if (s->active == 0 && s->timer == 0)
                        {
                            s->active = 1;
                            s->timer = (s32)(1.5f * (f32)lbl_803f5ed4[work->level]);
                            toSpawn--;
                            if (toSpawn <= 0)
                            {
                                break;
                            }
                        }
                    }
                }
            }

            {
                u32 pressed = wpadGetButtonsPressed(0);
                TimingButtonSlot * slot;
                for (i = 0; i < 3; i++)
                {
                    slot = &work->slots[i];
                    if ((pressed & slot->btnMask) && work->gauge < 1.0f)
                    {
                        if (slot->active != 0)
                        {
                            work->hitCount++;
                            ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_OK1");
                            work->gauge += 0.10000001f;
                            if (work->gauge > 1.0f)
                            {
                                work->gauge = 1.0f;
                            }
                            ((void (*)(s32, f32, f32, f32))func_800bdce4)(1, slot->x, slot->y, 0.0f);
                        }
                        else
                        {
                            work->hitCount--;
                            ((s32 (*)(const char *))spsndSFXOn)("SFX_I_AC_BUTTON_NG1");
                            work->gauge -= 0.030000003f;
                            if (work->gauge < 0.0f)
                            {
                                work->gauge = 0.0f;
                            }
                        }
                        slot->active = 0;
                        slot->timer = 24;
                    }
                }
            }

            if (work->hitCount < 0)
            {
                work->hitCount = 0;
            }
            if (work->hitCount > 15)
            {
                work->hitCount = 15;
            }

            ((void (*)(s32, s16))spsndSFX_pit)(work->sfxId, (s16)((work->hitCount * 4096) / 15));

            for (i = 0; i < 3; i++)
            {
                if (work->slots[i].timer > 0)
                {
                    if (--work->slots[i].timer <= 0)
                    {
                        if (work->slots[i].active != 0)
                        {
                            work->slots[i].active = 0;
                            work->slots[i].timer = 24;
                        }
                        else
                        {
                            work->slots[i].timer = 0;
                        }
                    }
                }
            }
            break;

        case 20:
            ((void (*)(s32))spsndSFXOff)(work->sfxId);
            if (work->gauge < 1.0f / 6.0f)
            {
                entry->results = 2;
            }
            else if (work->gauge < 1.0f / 3.0f)
            {
                entry->results = 3;
            }
            else if (work->gauge < 0.5f)
            {
                entry->results = 4;
            }
            else if (work->gauge < 2.0f / 3.0f)
            {
                entry->results = 5;
            }
            else if (work->gauge < 5.0f / 6.0f)
            {
                entry->results = 6;
            }
            else
            {
                entry->results = 7;
            }
            work->state++;
            break;

        case 21:
            break;
    }
}

void func_80024b00(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_80024b10(s8 camId, AcEntry * entry)
{
    (void)camId;
    TimingButtonWork * work = (TimingButtonWork *)entry->acDefEntry;
    GXColor activeCol = { 255, 255, 255, entry->unknown_0x20[3] };
    GXColor inactiveCol = { 128, 128, 128, entry->unknown_0x20[3] };
    Mtx34 mtx;
    s32 arg0 = 0;

    PSMTXTrans(mtx, work->slots[0].x, work->slots[0].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, 5, work->slots[0].active != 0 ? activeCol : inactiveCol);

    PSMTXTrans(mtx, work->slots[1].x, work->slots[1].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, 1, work->slots[1].active != 0 ? activeCol : inactiveCol);

    PSMTXTrans(mtx, work->slots[2].x, work->slots[2].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, 3, work->slots[2].active != 0 ? activeCol : inactiveCol);

    if (work->dispGauge < work->gauge)
    {
        work->dispGauge += 0.01f;
        if (work->dispGauge > work->gauge)
        {
            work->dispGauge = work->gauge;
        }
    }
    else
    {
        work->dispGauge -= 0.01f;
        if (work->dispGauge < work->gauge)
        {
            work->dispGauge = work->gauge;
        }
    }

    if (work->dispGauge >= 1.0f)
    {
        arg0 |= 1;
    }

    ((void (*)(s32, s32, f32, f32, f32, f32, f32, f32, u8, f32))func_8003f934)(
        arg0, 4, 0.0f, 0.0f, work->dispGauge, 25.0f, 50.0f, 75.0f, entry->unknown_0x20[3], 1.0f);
}

}
