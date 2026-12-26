#include <common.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/wpadmgr.h>
#include <wii/kpad.h>
#include <wii/wpad.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

// .bss
static WpadWork work;

// .sdata
static WpadWork * wp = &work;

WpadWork * wpadGetWork()
{
    return wp;
}

static void * wpad_alloc(u32 size)
{
    return __memAlloc(HEAP_WPAD, size);
}

static bool wpad_free(void * ptr)
{
    // Doesn't even try to free and just tells the library it failed (seems the library doesn't use
    // it anyway?)
    (void) ptr;

    return false;
}

void wpadInit()
{
    memset(wp, 0, sizeof(*wp));

    WPADRegisterAllocator(&wpad_alloc, &wpad_free);

    KPADInit();

    for (int i = 0; i < 4; i++)
    {
        KPADCalibrateDPD(i);
        KPADSetPosParam(i, 0.1f, 1.0f);
        KPADSetHoriParam(i, 0.1f, 1.0f);
        KPADSetDistParam(i, 0.1f, 1.0f);
        KPADSetAccParam(i, 0.1f, 1.0f);
        KPADSetBtnRepeat(i, 0.375f, 0.125f);
    }

    KPADSetFSStickClamp(0xf, 0x57); // sets nunchuck clamping despite the game never using it..?

    for (int i = 0; i < 4; i++)
    {
        wp->rumblePrev[i] = 0;
        wp->enableRumble[i] = 0;
    }

    wp->flags &= ~WPAD_FLAG_ENABLE_CURSOR;

    WPADSetAutoSleepTime(4);
}

void wpadAllRumbleOff()
{
    for (int i = 0; i < 4; i++)
        WPADControlMotor(i, 0);
}

static s8 getStickX(KPADStatus * status)
{
    if (status->extensionType == KPAD_EXTENSION_FS)
        return (s8) (status->extension.fs.stickPos.x * 127.0f);
    return 0;
}

static s8 getStickY(KPADStatus * status)
{
    if (status->extensionType == KPAD_EXTENSION_FS)
        return (s8) (status->extension.fs.stickPos.y * 127.0f);
    return 0;
}

static void haarWavelet(const f32 * src, f32 * low, f32 * high, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        f32 a = *src++;
        f32 b = *src++;
        *low = (1.4142135f * (a + b)) / 2.0f;
        *high = 1.4142135f * a - *low;
        low++;
        high++;
    }
}

void wpadMain()
{
    s32 i;
    f32 accBuf[60];
    f32 lowBuf[30];
    f32 highBuf[30];

    for (i = 0; i < 4; i++)
    {
        wp->kpadReadRet[i] = KPADRead(i, wp->statuses[i], WPAD_STATUS_COUNT);
    }

    for (i = 0; i < 4; i++)
    {
        if (wp->statuses[i][0].error == 0 && wp->statuses[i][0].buttonsHeld != 0)
            break;
    }
    if (i < 4)
        gp->lastButtonPressTime = gp->time;

    for (i = 0; i < 4; i++)
    {
        KPADStatus * status = &wp->statuses[i][0];
        if (status->error != 0)
        {
            Vec2 zero = { 0.0f, 0.0f };
            status->dpdStatus = 0;
            status->pointingPos = zero;
            wp->pointingPos[i] = status->pointingPos;
        }
        else
        {
            if (status->dpdStatus == 0)
                status->pointingPos = wp->pointingPos[i];
            else
                wp->pointingPos[i] = status->pointingPos;

            if (wp->flags & WPAD_FLAG_ENABLE_CURSOR)
            {
                if (!WPADIsDpdEnabled(i))
                    KPADEnableDPD(i);
            }
            else
            {
                if (WPADIsDpdEnabled(i))
                    KPADDisableDPD(i);
            }
        }
    }

    for (i = 59; i > 0; i--)
    {
        s32 prev = i - 1;
        for (s32 j = 0; j < 4; j++)
        {
            wp->pastStatuses[j][i] = wp->pastStatuses[j][prev];
        }
    }
    for (i = 0; i < 4; i++)
    {
        wp->pastStatuses[i][0] = wp->statuses[i][0];
    }

    for (i = 0; i < 4; i++)
    {
        KPADStatus * status = &wp->statuses[i][0];
        if (status->error == 0)
        {
            if ((status->buttonsHeld & ~WPAD_BTN_REPEAT) != wp->unknown_0x9d3c[i])
            {
                wp->unknown_0x9d4c[i] = 0;
                wp->unknown_0x9d60[i] = gp->time;
            }
            wp->unknown_0x9d4c[i] = (s32) OSTicksToMilliseconds(gp->time - wp->unknown_0x9d60[i]);
            wp->unknown_0x9d3c[i] = status->buttonsHeld & ~WPAD_BTN_REPEAT;
        }
    }

    for (i = 0; i < 60; i++)
    {
        accBuf[i] = wp->pastStatuses[0][i].acceleration.y;
    }

    haarWavelet(accBuf, lowBuf, highBuf, 30);

    for (i = 0; i < 30; i++)
    {
        accBuf[i] = lowBuf[i];
    }

    haarWavelet(accBuf, wp->unknown_0x9d80, highBuf, 15);

    wp->unknown_0x9dc0 = func_80237750();

    for (i = 0; i < 4; i++)
    {
        u32 dir = 0;
        if (wp->statuses[i][0].error == 0)
        {
            if (getStickX(&wp->statuses[i][0]) < -48)
                dir |= 4;
            if (getStickX(&wp->statuses[i][0]) > 48)
                dir |= 8;
            if (getStickY(&wp->statuses[i][0]) < -48)
                dir |= 2;
            if (getStickY(&wp->statuses[i][0]) > 48)
                dir |= 1;

            wp->unknown_0x14[i] = dir & (dir ^ wp->unknown_0x4[i]);
            wp->unknown_0x24[i] = wp->unknown_0x14[i];
            if (dir != 0 && dir == wp->unknown_0x4[i])
            {
                if (--wp->unknown_0x34[i] == 0)
                {
                    wp->unknown_0x24[i] = dir;
                    wp->unknown_0x34[i] = (u32) ((gp->fps * 6) / 60);
                }
            }
            else
            {
                wp->unknown_0x34[i] = (u32) ((gp->fps * 24) / 60);
            }
            wp->unknown_0x4[i] = dir;
        }
    }

    if (WPADIsMotorEnabled())
    {
        for (i = 0; i < 4; i++)
        {
            if (wp->statuses[i][0].error == 0)
            {
                if (gp->disableRumble[i])
                {
                    if (wp->rumblePrev[i] != wp->enableRumble[i])
                    {
                        WPADControlMotor(i, 0);
                        wp->enableRumble[i] = false;
                        wp->rumblePrev[i] = false;
                    }
                }
                else
                {
                    if (wp->rumblePrev[i] != wp->enableRumble[i])
                    {
                        switch (wp->enableRumble[i])
                        {
                            case 0:
                                WPADControlMotor(i, 0);
                                break;
                            case 1:
                                WPADControlMotor(i, 1);
                                break;
                        }
                        wp->rumblePrev[i] = wp->enableRumble[i];
                    }
                }
            }
        }
    }
}

void wpadCursorOn()
{
    wp->flags |= WPAD_FLAG_ENABLE_CURSOR;
}

void wpadCursorOff()
{
    wp->flags &= ~WPAD_FLAG_ENABLE_CURSOR;
}

bool wpadGetCursorStatus()
{
    return (wp->flags & WPAD_FLAG_ENABLE_CURSOR) != 0;
}

void wpadRumbleOn(s32 controller)
{
    wp->enableRumble[controller] = true;
}

void wpadRumbleOff(s32 controller)
{
    wp->enableRumble[controller] = false;
}

bool wpadGetRumbleStatus(s32 controller)
{
    return wp->enableRumble[controller];
}

u32 wpadGetButtonsHeld(s32 controller)
{
    return wp->statuses[controller]->buttonsHeld;
}

u32 wpadGetButtonsReleased(s32 controller)
{
    return wp->statuses[controller]->buttonsReleased;
}

u32 wpadGetButtonsPressed(s32 controller)
{
    return wp->statuses[controller]->buttonsPressed;
}

u32 wpadGetButtonsHeldRepeat(s32 controller)
{
    u32 held = wp->statuses[controller][0].buttonsHeld;
    return held & WPAD_BTN_REPEAT ? held : 0;
}

u32 func_802376e4(s32 controller)
{
    if (wp->unknown_0x9d4c[controller] > 50)
        return wp->unknown_0x9d3c[controller];
    else
        return 0;
}

void func_80237710(s32 controller)
{
    wp->unknown_0x9d4c[controller] = 0;
    wp->unknown_0x9d60[controller] = gp->time;
}

bool func_80237750()
{
    s32 q;
    s32 i;
    s32 count;
    f32 x;

    if (wp->unknown_0x9dc1 != 0 && wp->unknown_0x9d80[0] <= wp->unknown_0x9d80[1])
        wp->unknown_0x9dc1 = 0;

    if (wp->unkknown_0x9dbc > 0.0f)
    {
        wp->unkknown_0x9dbc -= 0.2f;
        return 1;
    }

    if (wp->unknown_0x9dc1 != 0)
        return 0;

    for (i = 0; i < 14; i++)
    {
        if (wp->unknown_0x9d80[i] < wp->unknown_0x9d80[i + 1])
            break;
    }
    if (i == 0 || i >= 14)
        return 0;

    q = i;

    count = 0;
    for (; i < 14; i++)
    {
        if (wp->unknown_0x9d80[i] >= wp->unknown_0x9d80[i + 1])
            break;

        if (fabsf(wp->unknown_0x9d80[i] - wp->unknown_0x9d80[i + 1]) <= 0.01f)
        {
            if (++count > 1)
                break;
        }
        else
        {
            count = 0;
        }
    }
    if (i >= 14)
        return 0;

    if (wp->unknown_0x9d80[i] > wp->unknown_0x9d80[0])
        return 0;

    if (wp->unknown_0x9d80[i] - wp->unknown_0x9d80[q] < 0.1f)
        return 0;

    x = wp->unknown_0x9d80[0] - wp->unknown_0x9d80[q];
    if (x < 1.0f)
        return 0;

    wp->unkknown_0x9dbc = x / q;

    if (wp->unkknown_0x9dbc < 0.75f)
    {
        wp->unkknown_0x9dbc = 0.0f;
        return 0;
    }

    if (wp->unkknown_0x9dbc > 3.0f)
        wp->unkknown_0x9dbc *= 1.25f;

    wp->unknown_0x9dc1 = 1;

    return 1;
}
}
