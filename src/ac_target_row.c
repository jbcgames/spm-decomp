#include <common.h>
#include <msl/string.h>
#define func_8003f934 _hdr_func_8003f934
#include <spm/acdrv.h>
#undef func_8003f934
#include <spm/camdrv.h>
#define dispEntry _hdr_dispEntry
#include <spm/dispdrv.h>
#undef dispEntry
#include <spm/effdrv.h>
#define iconDispGxCol _hdr_iconDispGxCol
#define iconDispGxAlpha _hdr_iconDispGxAlpha
#include <spm/icondrv.h>
#undef iconDispGxCol
#undef iconDispGxAlpha
#include <spm/memory.h>
#include <spm/spmario.h>
#define spsndSFXOn _hdr_spsndSFXOn
#define spsndSFXOff _hdr_spsndSFXOff
#define spsndSFX_pit _hdr_spsndSFX_pit
#include <spm/spmario_snd.h>
#undef spsndSFXOn
#undef spsndSFXOff
#undef spsndSFX_pit
#include <spm/system.h>
#define wpadGetWork _hdr_wpadGetWork
#define wpadGetButtonsPressed _hdr_wpadGetButtonsPressed
#define wpadGetRumbleStatus _hdr_wpadGetRumbleStatus
#define wpadRumbleOn _hdr_wpadRumbleOn
#define wpadRumbleOff _hdr_wpadRumbleOff
#include <spm/wpadmgr.h>
#undef wpadGetWork
#undef wpadGetButtonsPressed
#undef wpadGetRumbleStatus
#undef wpadRumbleOn
#undef wpadRumbleOff
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam);
s32 spsndSFXOn(const char * name);
void spsndSFXOff(s32 id);
void spsndSFX_pit(s32 id, s16 pitch);
void * wpadGetWork(void);
u32 wpadGetButtonsPressed(s32 controller);
u8 wpadGetRumbleStatus(s32 controller);
void wpadRumbleOn(s32 controller);
void wpadRumbleOff(s32 controller);
EffEntry * func_80094020(s32 type, s32 unk, f32 x, f32 y, f32 z);
void func_800941a4(EffEntry * entry, s32 cameraId);
void func_800bdce4(s32 type, f32 x, f32 y, f32 z);
void func_8003f934(s32 flags, s32 param_2, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, u8 alpha, f32 f7);
void iconDispGxCol(Mtx34 mtx, u16 flags, s32 iconId, GXColor col);
void iconDispGxAlpha(Vec3 * pos, u16 flags, s32 iconId, f32 scale, u8 alpha);

typedef struct
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ u8 alpha;
    /* 0x11 */ u8 pad_11[3];
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 scale;
} TargetRowSlot;
SIZE_ASSERT(TargetRowSlot, 0x1C)

typedef struct
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 gauge;
    /* 0x0C */ s32 spawnTimer;
    /* 0x10 */ f32 dispGauge;
    /* 0x14 */ s32 cursorState;
    /* 0x18 */ u8 cursorVisible;
    /* 0x19 */ u8 pad_19[3];
    /* 0x1C */ f32 cursorX;
    /* 0x20 */ f32 cursorY;
    /* 0x24 */ f32 cursorScale;
    /* 0x28 */ TargetRowSlot slots[5];
    /* 0xB4 */ s32 sfxId;
    /* 0xB8 */ s32 rumbleTimer;
    /* 0xBC */ s32 hitFlashTimer;
} TargetRowWork;
SIZE_ASSERT(TargetRowWork, 0xC0)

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

static s32 lbl_803f5ee8[2] = { 20, 0 };

void func_800236ac(AcEntry * entry);
void func_800237b0(AcEntry * entry);
void func_800239a8(AcEntry * entry);
void func_80023d04(AcEntry * entry);
void func_8002411c(AcEntry * entry);
void func_8002412c(s32 camId, void * param);
void func_800241d4(s32 camId, void * param);
void func_8002443c(AcEntry * entry);

void func_800236ac(AcEntry * entry)
{
    TargetRowWork * work;
    f32 x;
    f32 y;
    s32 i;

    entry->flags |= 4;
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(TargetRowWork));
    work = (TargetRowWork *) entry->acDefEntry;
    memset(work, 0, sizeof(TargetRowWork));

    work->state = 0;
    work->timer = 600;
    work->spawnTimer = 10;

    y = 60.0f;
    x = -220.0f;
    for (i = 0; i < 5; i++)
    {
        work->slots[i].state = 0;
        work->slots[i].x = x;
        work->slots[i].y = y;
        work->slots[i].scale = 1.0f;
        x += 110.0f;
    }

    work->cursorState = 0;
    work->cursorX = work->slots[0].x;
    work->cursorY = (f32) (f64) work->slots[0].y;
    work->cursorScale = 1.0f;
    work->cursorVisible = 0;
}

void func_800237b0(AcEntry * entry)
{
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;

    if (work->hitFlashTimer > 0)
    {
        work->hitFlashTimer--;
    }

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->sfxId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
            spsndSFX_pit(work->sfxId, (s16) ((4096.0f * work->gauge) / 16.0f));
            func_800239a8(entry);
            func_80023d04(entry);
            if (work->rumbleTimer > 0)
            {
                if (--work->rumbleTimer <= 0)
                {
                    wpadRumbleOff(0);
                }
            }
            if (--work->timer < 0)
            {
                work->state = 20;
            }
            break;

        case 20:
            spsndSFXOff(work->sfxId);
            if (wpadGetRumbleStatus(0))
            {
                wpadRumbleOff(0);
            }
            if (work->gauge < 16.0f)
            {
                f32 ratio = work->gauge / 16.0f;
                if (ratio < 0.2f)
                {
                    entry->results = 3;
                }
                else if (ratio < 0.4f)
                {
                    entry->results = 4;
                }
                else if (ratio < 0.6f)
                {
                    entry->results = 5;
                }
                else if (ratio < 0.8f)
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
                entry->results = 7;
            }
            work->state++;
            break;

        case 21:
            break;
    }

    if (work->state < 20)
    {
        dispEntry(CAM_ID_2D, 10, 0.0f, func_800241d4, entry);
    }
}

void func_800239a8(AcEntry * entry)
{
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    u8 * wp = (u8 *) wpadGetWork();

    switch (work->cursorState)
    {
        case 0:
            if (work->state == 10)
            {
                work->cursorState = 10;
            }
            break;

        case 10:
            if (*(s8 *) (wp + 0xCA) > 1 && (wpadGetButtonsPressed(0) & 0x800))
            {
                f32 curMinX = work->cursorX - 20.0f;
                f32 curMaxX = work->cursorX + 20.0f;
                f32 curMaxY = work->cursorY + 20.0f;
                f32 curMinY = work->cursorY - 20.0f;
                s32 hit = 0;
                TargetRowSlot * slot;
                s32 i;

                for (i = 0; i < 5; i++)
                {
                    slot = &work->slots[i];
                    f32 slotMinX = slot->x - 15.0f;
                    f32 slotMaxX = slot->x + 15.0f;
                    f32 slotMaxY = slot->y + 15.0f;
                    f32 slotMinY = slot->y - 15.0f;
                    s32 overlap = 0;

                    if (((slotMinX <= curMinX && curMinX <= slotMaxX) ||
                         (slotMinX <= curMaxX && curMaxX <= slotMaxX)) &&
                        ((slotMinY <= curMaxY && curMaxY <= slotMaxY) ||
                         (slotMinY <= curMinY && curMinY <= slotMaxY)))
                    {
                        overlap = 1;
                    }

                    if (((curMinX <= slotMinX && slotMinX <= curMaxX) ||
                         (curMinX <= slotMaxX && slotMaxX <= curMaxX)) &&
                        ((curMinY <= slotMaxY && slotMaxY <= curMaxY) ||
                         (curMinY <= slotMinY && slotMinY <= curMaxY)))
                    {
                        overlap = 1;
                    }

                    if (overlap != 0 && slot->state >= 10 && slot->state < 40 && slot->alpha >= 64)
                    {
                        hit = 1;
                        break;
                    }
                }

                if (hit != 0)
                {
                    EffEntry * eff = func_80094020(0, 0, slot->x, slot->y, 0.0f);
                    func_800941a4(eff, CAM_ID_2D);
                    work->gauge += (4.0f / 3.0f);
                    if (work->gauge > 16.0f)
                    {
                        work->gauge = 16.0f;
                    }
                    slot->state = 40;
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                    work->hitFlashTimer = 4;
                    work->rumbleTimer = 5;
                    wpadRumbleOn(0);
                }
                else if (work->gauge < 16.0f)
                {
                    work->gauge -= (2.0f / 3.0f);
                    if (work->gauge < 0.0f)
                    {
                        work->gauge = 0.0f;
                    }
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                    func_800bdce4(2, work->cursorX, work->cursorY, 0.0f);
                }
            }

            work->cursorVisible = 0;
            if (*(u8 *) (wp + 0xC8) <= 1 && *(s8 *) (wp + 0xCA) > 1)
            {
                work->cursorX = *(f32 *) (wp + 0x8C) * (gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect) / 2.0f;
                work->cursorY = *(f32 *) (wp + 0x90) * (f32) (-gp->framebufferHeight) / 2.0f;
                work->cursorVisible = 1;
            }
            break;
    }
}

void func_80023d04(AcEntry * entry)
{
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    TargetRowSlot * slot;
    s32 i;

    if (--work->spawnTimer < 0)
    {
        s32 activeCount;
        s32 maxActive = (work->gauge < 16.0f) ? 3 : 0;

        activeCount = 0;
        for (i = 0; i < 5; i++)
        {
            if (work->slots[i].state >= 10)
            {
                activeCount++;
            }
        }

        if (maxActive > activeCount)
        {
            s32 start = irand(4);
            for (i = 0; i < 5; i++)
            {
                s32 idx = (start + i) % 5;
                if (work->slots[idx].state == 0)
                {
                    work->slots[idx].state = 10;
                    break;
                }
            }
        }

        work->spawnTimer = irand(5) + 10;
    }

    slot = work->slots;
    for (i = 0; i < 5; i++, slot++)
    {
        switch (slot->state)
        {
            case 0:
                break;

            case 10:
                slot->timer = 0;
                slot->rotY = 0.0f;
                slot->state++;
            case 11:
                slot->timer++;
                slot->rotY = intplGetValue(4, 180.0f, 1080.0f, slot->timer, 30);
                slot->alpha = (u8) intplGetValue(0, 0.0f, 255.0f, slot->timer, 30);
                if (slot->timer >= 30)
                {
                    slot->alpha = 255;
                    slot->rotY = 0.0f;
                    slot->state = 20;
                }
                break;

            case 20:
            {
                f32 ratio = work->gauge / 16.0f;
                if (ratio < 0.5f)
                {
                    slot->timer = 90;
                }
                else if (ratio < 0.8f)
                {
                    slot->timer = 60;
                }
                else
                {
                    slot->timer = 45;
                }
                slot->state++;
            }
            case 21:
                if (--slot->timer < 0)
                {
                    slot->state = 30;
                }
                break;

            case 30:
                slot->timer = 0;
                slot->state++;
            case 31:
                slot->timer++;
                slot->rotY = intplGetValue(1, 0.0f, 900.0f, slot->timer, 30);
                slot->alpha = (u8) intplGetValue(0, 255.0f, 0.0f, slot->timer, 30);
                if (slot->timer >= 30)
                {
                    slot->alpha = 0;
                    slot->rotY = 0.0f;
                    slot->state = 40;
                }
                break;

            case 40:
                slot->alpha = 0;
                slot->rotY = 0.0f;
                slot->timer = 30;
                slot->state++;
            case 41:
                if (--slot->timer < 0)
                {
                    slot->state = 0;
                }
                break;
        }
    }
}

void func_8002411c(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void func_8002412c(s32 camId, void * param)
{
    (void) camId;
    AcEntry * entry = (AcEntry *) param;
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    s32 flags = 0;
    f32 target = work->gauge / 16.0f;

    if (work->dispGauge < target)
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

    if (work->dispGauge >= 1.0f)
    {
        flags |= 1;
    }
    if (work->hitFlashTimer > 0)
    {
        flags |= 4;
    }

    func_8003f934(flags, 4, 0.0f, -40.0f, work->dispGauge, 25.0f, 50.0f, 75.0f, entry->unknown_0x20[3], 1.0f);
}

void func_800241d4(s32 camId, void * param)
{
    (void) camId;
    AcEntry * entry = (AcEntry *) param;
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    s32 i2;
    TargetRowSlot * slot;
    s32 i;
    s32 j;
    Mtx34 rotMtx;
    Mtx34 transMtx;
    Vec3 cursorPos;
    u16 unusedFlipFlags[4] = { 0, 4, 8, 12 };
    f32 curOffX[4] = { -20.0f, 20.0f, -20.0f, 20.0f };
    f32 slotOffX[4] = { -8.0f, 8.0f, -8.0f, 8.0f };
    Vec3 slotPos;
    u16 flipFlags[4] = { 0, 4, 8, 12 };
    (void) unusedFlipFlags;

    for (i = 0, slot = work->slots; i < 5; i++, slot++)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(rotMtx, 'y', (f32) DEG_TO_RAD(slot->rotY));
        PSMTXTrans(transMtx, slot->x, slot->y - 36.0f, 0.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(transMtx, rotMtx, rotMtx);
        iconDispGxCol(rotMtx, 0x10, 0x24,
            (GXColor) { 0xFF, 0xFF, 0xFF, (u8) ((slot->alpha * entry->unknown_0x20[3]) / 255) });
    }

    slot = work->slots;
    for (i2 = 0; i2 < 5; i2++)
    {
        for (j = 0; j < 4; j++)
        {
            slotPos.x = slot->x + slot->scale * slotOffX[j];
            slotPos.y = slot->y;
            slotPos.z = 0.0f;
            iconDispGxAlpha(&slotPos, (u16) (flipFlags[j] | 0x10), 0x21, slot->scale, entry->unknown_0x20[3]);
        }
        slot++;
    }

    if (work->cursorVisible != 0)
    {
        for (j = 0; j < 4; j++)
        {
            cursorPos.x = work->cursorX + work->cursorScale * curOffX[j];
            cursorPos.y = work->cursorY;
            cursorPos.z = 0.0f;
            iconDispGxAlpha(&cursorPos, (u16) (flipFlags[j] | 0x10), 0x20, work->cursorScale, 0xFF);
        }
    }
}

void func_8002443c(AcEntry * entry)
{
    TimingButtonWork * work;

    entry->results = 0;
    work = (TimingButtonWork *) __memAlloc(HEAP_MAP, sizeof(TimingButtonWork));
    entry->acDefEntry = work;
    memset(work, 0, sizeof(TimingButtonWork));

    work->slots[0].btnMask = 0x800;
    work->slots[0].timer = lbl_803f5ee8[0];
    work->slots[0].x = -70.0f;
    work->slots[0].y = 64.0f;

    work->slots[1].btnMask = 0x200;
    work->slots[1].timer = lbl_803f5ee8[0];
    work->slots[1].x = 25.0f;
    work->slots[1].y = 64.0f;

    work->slots[2].btnMask = 0x100;
    work->slots[2].timer = lbl_803f5ee8[0];
    work->slots[2].x = 80.0f;
    work->slots[2].y = 64.0f;
}

}
