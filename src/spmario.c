#define SCGetAspectRatio _hdr_SCGetAspectRatio
#define SCGetProgressiveMode _hdr_SCGetProgressiveMode
#define SCGetLanguage _hdr_SCGetLanguage
#define VIInit _hdr_VIInit
#define VIGetTvFormat _hdr_VIGetTvFormat
#define VIGetScanMode _hdr_VIGetScanMode
#define VIGetDTVStatus _hdr_VIGetDTVStatus
#define VISetVSyncTimingTest _hdr_VISetVSyncTimingTest
#define VISetPostRetraceCallback _hdr_VISetPostRetraceCallback
#define DEMOInit _hdr_DEMOInit
#define GXSetCopyClear _hdr_GXSetCopyClear
#define DVDGetDriveStatus _hdr_DVDGetDriveStatus
#define DVDSetAutoFatalMessaging _hdr_DVDSetAutoFatalMessaging
#define wpadAllRumbleOff _hdr_wpadAllRumbleOff
#define func_802f4d0c _hdr_func_802f4d0c
#define func_802f54a0 _hdr_func_802f54a0

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/bgdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/debug.h>
#include <spm/dispdrv.h>
#include <spm/dvdmgr.h>
#include <spm/effdrv.h>
#include <spm/envdrv.h>
#include <spm/evtmgr.h>
#include <spm/extdrv.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/framedrv.h>
#include <spm/hitdrv.h>
#include <spm/homebuttondrv.h>
#include <spm/hud.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/itemdrv.h>
#include <spm/lightdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/nandmgr.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/pausewin.h>
#include <spm/relmgr.h>
#include <spm/romfont.h>
#include <spm/seqdrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/sptexture.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <spm/winmgr.h>
#include <spm/wpadmgr.h>
#include <wii/DEMOInit.h>
#include <wii/dvd.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <wii/sc.h>
#include <wii/vi.h>
#include <wii/wpad.h>
#include <nw4r/snd.hpp>
#include <msl/string.h>

#undef SCGetAspectRatio
#undef SCGetProgressiveMode
#undef SCGetLanguage
#undef VIInit
#undef VIGetTvFormat
#undef VIGetScanMode
#undef VIGetDTVStatus
#undef VISetVSyncTimingTest
#undef VISetPostRetraceCallback
#undef DEMOInit
#undef GXSetCopyClear
#undef DVDGetDriveStatus
#undef DVDSetAutoFatalMessaging
#undef wpadAllRumbleOff
#undef func_802f4d0c
#undef func_802f54a0

extern "C" {

typedef struct
{
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} SpmGXRenderModeObj;

u8 SCGetAspectRatio(void);
u8 SCGetProgressiveMode(void);
u8 SCGetLanguage(void);
void VIInit(void);
u32 VIGetTvFormat(void);
u32 VIGetScanMode(void);
u32 VIGetDTVStatus(void);
void VISetVSyncTimingTest(void);
void * VISetPostRetraceCallback(void (*callback)(u32));
void DEMOInit(const SpmGXRenderModeObj * mode);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
s32 DVDGetDriveStatus(void);
BOOL DVDSetAutoFatalMessaging(BOOL enable);
void wpadAllRumbleOff(s32 flag);
void * func_802f4d0c(void);
void func_802f54a0(void * inst, f32 volume, s32 frames);

static inline void OSInitFastCast(void)
{
#ifndef TARGET_PC
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
#endif
}

// .data
static SpmGXRenderModeObj rmode0 = { 0x00, 608, 480, 480, 30, 0, 660, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode1 = { 0x00, 608, 480, 480, 17, 0, 686, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode2 = { 0x02, 608, 480, 480, 30, 0, 660, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode3 = { 0x02, 608, 480, 480, 17, 0, 686, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode4 = { 0x04, 608, 480, 568, 30, 6, 660, 568, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode5 = { 0x04, 608, 480, 568, 19, 6, 682, 568, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode6 = { 0x14, 608, 480, 480, 30, 0, 660, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode7 = { 0x14, 608, 480, 480, 17, 0, 686, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode8 = { 0x16, 608, 480, 480, 30, 0, 660, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode9 = { 0x16, 608, 480, 480, 17, 0, 686, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode10 = { 0x08, 608, 480, 480, 30, 0, 660, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode11 = { 0x08, 608, 480, 480, 17, 0, 686, 480, 1, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode12 = { 0x0a, 608, 480, 480, 30, 0, 660, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };
static SpmGXRenderModeObj rmode13 = { 0x0a, 608, 480, 480, 17, 0, 686, 480, 0, 0, 0,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 } };

// .bss
SpmarioGlobals spmario;
static OSThread DVDCheckThread;
static u8 dvdCheckStack[0x1000];
static u32 lbl_80528370[4];
static OSTime lbl_80528380[4];

// .sdata
SpmarioGlobals * gp = &spmario;

// .sbss
static bool unusedZero;
static s32 startTick;
static bool doResetButtonRestart;
static bool doShutdown;
static bool doHomeButtonRestart;
static bool doReturnToMenu;
static s32 resetCode;
s32 _spmarioSystemLevel;
static OSThread * pMainThread;

static void viPostCallback(u32 retraceCount);
static void wiiDvdCheckThread(void * param);
static void wiiRumbleCheck();

static inline void spmarioResetCheck(bool fromDvdThread)
{
    if (DVDGetDriveStatus() == -1 && doResetButtonRestart)
    {
        doResetButtonRestart = false;
        OSSetResetCallback((PowerCallback *) resetButtonRestart);
    }

    if (doShutdown && DVDGetDriveStatus() == -1 && doShutdown)
    {
        doShutdown = false;
    }

    if (doResetButtonRestart || doHomeButtonRestart)
    {
        VISetBlack(true);
        VIFlush();
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIWaitForRetrace();
        wpadAllRumbleOff(1);
        spsndExit();
        DVDMgrDelete();
        if (OSGetCurrentThread() != &DVDCheckThread)
            OSCancelThread(&DVDCheckThread);
        while (nandIsExec())
        {
            nandMain();
            VIWaitForRetrace();
        }
        if (fromDvdThread)
            OSReturnToMenu();
        else
            OSRestart(resetCode);
        while (true)
            ;
    }

    if (doShutdown)
    {
        VISetBlack(true);
        VIFlush();
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIWaitForRetrace();
        wpadAllRumbleOff(0);
        spsndExit();
        DVDMgrDelete();
        if (OSGetCurrentThread() != &DVDCheckThread)
            OSCancelThread(&DVDCheckThread);
        while (nandIsExec())
        {
            nandMain();
            VIWaitForRetrace();
        }
        OSShutdownSystem();
        while (true)
            ;
    }

    if (doReturnToMenu)
    {
        VISetBlack(true);
        VIFlush();
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIWaitForRetrace();
        wpadAllRumbleOff(1);
        spsndExit();
        DVDMgrDelete();
        if (OSGetCurrentThread() != &DVDCheckThread)
            OSCancelThread(&DVDCheckThread);
        while (nandIsExec())
        {
            nandMain();
            VIWaitForRetrace();
        }
        OSReturnToMenu();
        while (true)
            ;
    }
}

static inline void spmarioDemoInit(bool isWide, const SpmGXRenderModeObj * mode43, const SpmGXRenderModeObj * mode169)
{
    DemoUseMEMHeap = 0;
    const SpmGXRenderModeObj * mode = mode169;
    if (!isWide)
        mode = mode43;
    DEMOInit(mode);
}

void spmarioInit()
{
    bool isWide = (SCGetAspectRatio() == 1);
    VIInit();

    if (((u32) OSGetResetCode() >> 31) == 0)
    {
        if (SCGetProgressiveMode() == 1 && VIGetDTVStatus() != 0)
        {
            if (VIGetTvFormat() == 0)
            {
                if (VIGetScanMode() == 2)
                {
                    spmarioDemoInit(isWide, &rmode2, &rmode3);
                }
                else
                {
                    VISetVSyncTimingTest();
                    spmarioDemoInit(isWide, &rmode2, &rmode3);
                    for (s32 i = 0; i < 100; i++)
                        VIWaitForRetrace();
                }
                resetCode = 1;
            }
            else if (VIGetTvFormat() == 1 || VIGetTvFormat() == 5)
            {
                if (VIGetScanMode() == 2)
                {
                    spmarioDemoInit(isWide, &rmode8, &rmode9);
                }
                else
                {
                    VISetVSyncTimingTest();
                    spmarioDemoInit(isWide, &rmode8, &rmode9);
                    for (s32 i = 0; i < 100; i++)
                        VIWaitForRetrace();
                }
                resetCode = 3;
            }
            else
            {
                if (VIGetScanMode() == 2)
                {
                    spmarioDemoInit(isWide, &rmode12, &rmode13);
                }
                else
                {
                    VISetVSyncTimingTest();
                    spmarioDemoInit(isWide, &rmode12, &rmode13);
                    for (s32 i = 0; i < 100; i++)
                        VIWaitForRetrace();
                }
                resetCode = 6;
            }
        }
        else
        {
            if (VIGetTvFormat() == 0)
            {
                spmarioDemoInit(isWide, &rmode0, &rmode1);
                resetCode = 2;
            }
            else if (VIGetTvFormat() == 1)
            {
                spmarioDemoInit(isWide, &rmode4, &rmode5);
                resetCode = 5;
            }
            else if (VIGetTvFormat() == 5)
            {
                spmarioDemoInit(isWide, &rmode6, &rmode7);
                resetCode = 4;
            }
            else
            {
                spmarioDemoInit(isWide, &rmode10, &rmode11);
                resetCode = 7;
            }
        }
    }
    else
    {
        resetCode = OSGetResetCode() & 0x3fffffff;
        switch (resetCode)
        {
            case 1:
                spmarioDemoInit(isWide, &rmode2, &rmode3);
                break;
            case 2:
                spmarioDemoInit(isWide, &rmode0, &rmode1);
                break;
            case 3:
                spmarioDemoInit(isWide, &rmode8, &rmode9);
                break;
            case 4:
                spmarioDemoInit(isWide, &rmode6, &rmode7);
                break;
            case 5:
                spmarioDemoInit(isWide, &rmode4, &rmode5);
                break;
            case 6:
                spmarioDemoInit(isWide, &rmode12, &rmode13);
                break;
            case 7:
                spmarioDemoInit(isWide, &rmode10, &rmode11);
                break;
        }
    }

    OSInitFastCast();

    doResetButtonRestart = false;
    OSSetResetCallback((PowerCallback *) resetButtonRestart);
    doShutdown = false;
    OSSetPowerCallback((PowerCallback *) shutdownConsole);
    doHomeButtonRestart = false;
    doReturnToMenu = false;

    sysInitMutex();
    sysRandInit();
    unusedZero = false;
    startTick = (s32) OSGetTick();
    wpadInit();

    {
        GXColor clearColor = { 0, 0, 0, 0 };
        GXSetCopyClear(clearColor, 0xffffff);
    }

    memset(gp, 0, sizeof(*gp));
    gp->framebufferWidth = 608;
    gp->framebufferHeight = 480;

    SpmarioGlobals * g = gp;
    g->timePlayed = 0;
    *(OSTime *) (g->unknown_0x108 + 0) = 0;
    g->lastSaveLoadTime = OSGetTime();
    g->time = 0;
    *(OSTime *) (g->unknown_0x118 + 0x18) = 0;
    *(OSTime *) (g->unknown_0x118 + 0x10) = 0;
    *(OSTime *) (g->unknown_0x118 + 0x08) = 0;
    *(OSTime *) (g->unknown_0x118 + 0x00) = 0;

    if (VIGetTvFormat() == 0)
        gp->fps = 60;
    else if (VIGetTvFormat() == 5)
        gp->fps = 60;
    else
        gp->fps = 50;

    switch (SCGetLanguage())
    {
        case SC_LANGUAGE_JP:
            gp->language = 2;
            break;
        case SC_LANGUAGE_EN:
            gp->language = 2;
            break;
        case SC_LANGUAGE_GE:
            gp->language = 3;
            break;
        case SC_LANGUAGE_FR:
            gp->language = 4;
            break;
        case SC_LANGUAGE_SP:
            gp->language = 5;
            break;
        case SC_LANGUAGE_IT:
            gp->language = 6;
            break;
        case SC_LANGUAGE_DU:
            gp->language = 2;
            break;
    }

    if (gp->language == 0)
        strcpy(gp->saveName, "デフォルト");
    else
        strcpy(gp->saveName, "default");

    gp->systemLevelFlags = 0;
    gp->gameSpeed = 1.0f;

    {
        void * p = VISetPostRetraceCallback(viPostCallback);
        SPM_ASSERT_(745, !p, "すでになんか登録されてます\n");
    }

    romFontInit();
    pMainThread = OSGetCurrentThread();
    OSCreateThread(&DVDCheckThread, (ThreadFunc *) wiiDvdCheckThread, NULL,
                   dvdCheckStack + sizeof(dvdCheckStack), sizeof(dvdCheckStack), 8, 1);
    OSResumeThread(&DVDCheckThread);
    DVDSetAutoFatalMessaging(1);
    DVDMgrInit();
    debugInit();
    spsndInit();
    fileInit();
    smartInit();
    homebuttonInit();
    sptextureInit();
    dispInit();
    camInit();
    fontmgrInit();
    iconInit();
    windowInit();
    mapInit();
    hitInit();
    itemInit();
    npcInit();
    fadeInit();
    bgInit();
    shadowInit();
    evtmgrInit();
    animInit();
    msgInit();
    mobjInit();
    effInit();
    marioInit();
    pouchInit();
    caseInit();
    frameInit();
    imgInit();
    lightInit();
    offscreenInit();
    extInit();
    swInit();
    nandInit();
    envInit();
    winMgrInit();
    hudInit();
    pausewinInit();
    acInit();
    relInit();
    seqInit_SPMARIO();
    seqSetSeq(SEQ_LOGO, NULL, NULL);
}

void spmarioMain()
{
    wpadMain();
    if (!homebuttonMain())
    {
        seqMain();
        nandMain();
        sptextureMain();
        msgdrvMain();
        bgMain();
        shadowMain();
        animMain();
        camMain();
        windowMain();
        mapMain();
        hitMain();
        evtmgrMain();
        hitRecalcMatrices();
        mapDisp();
        marioMain();
        pouchMain();
        mobjMain();
        fadeMain();
        frameMain();
        imgMain();
        lightMain();
        offscreenMain();
        itemMain();
        npcMain();
        caseMain();
        iconMain();
        extMain();
        envMain();
        winMgrMain();
        hudMain();
        pausewinMain();
        acMain();
        effMain();
        relMain();
    }
    spsndMain();
    spmarioResetCheck(false);
}

void spmarioDisp()
{
    camDraw();
    g_bFirstSmartAlloc = false;
}

void spmarioSystemLevel(s32 level)
{
    switch (level)
    {
        case 0:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags &= ~3;
            evtStartAll(0xff);
            break;

        case 1:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags |= 1;
            evtStopAll(7);
            break;

        case 2:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags |= 3;
            evtStopAll(0xff);
            break;
    }
}

s32 spmarioGetSystemLevel()
{
    return _spmarioSystemLevel;
}

static void viPostCallback(u32 retraceCount)
{
    (void) retraceCount;
    OSTime now = OSGetTime();
    SpmarioGlobals * g = gp;
    OSTime * delta = (OSTime *) (g->unknown_0x108 + 0);

    *delta = now - g->lastSaveLoadTime;
    *delta = (OSTime) (g->gameSpeed * (f32) (*delta));

    if (g->discIsEjected == 0 && !func_80242198())
    {
        SpmarioGlobals * g2 = gp;
        OSTime * d = (OSTime *) (g2->unknown_0x108 + 0);
        g2->timePlayed += *d;
        OSTime maxTime = OSSecondsToTicks((OSTime) 359999999);
        if (g2->timePlayed > maxTime)
            g2->timePlayed = maxTime;

        if ((g2->systemLevelFlags & 2) == 0)
            *(OSTime *) (g2->unknown_0x118 + 0x08) += *d;
        if ((g2->systemLevelFlags & 1) == 0)
            *(OSTime *) (g2->unknown_0x118 + 0x00) += *d;
        g2->time += *d;
    }

    gp->lastSaveLoadTime = now;
    gp->frameCounter++;
    wiiRumbleCheck();
}

static void wiiDvdCheckThread(void * param)
{
    (void) param;
    bool isWide;
    bool suspended = false;
    isWide = (SCGetAspectRatio() == 1);

    while (true)
    {
        s32 msgId = 0;
        switch (DVDGetDriveStatus())
        {
            case 1:
                break;
            case 4:
                gp->discIsEjected = 1;
                msgId = 1;
                break;
            case 6:
                gp->discIsEjected = 1;
                msgId = 1;
                break;
            case 11:
                gp->discIsEjected = 1;
                msgId = 2;
                break;
            case 12:
                gp->discIsEjected = 1;
                msgId = 4;
                break;
            default:
                gp->discIsEjected = 0;
                break;
        }

        if (gp->discIsEjected && nandIsExec())
            gp->discIsEjected = 0;

        if (!suspended)
        {
            if (gp->discIsEjected)
            {
                OSSuspendThread(pMainThread);
                func_802f54a0(func_802f4d0c(), 0.0f, 100);
                suspended = true;
                for (s32 i = 0; i < 4; i++)
                    WPADControlMotor(i, 0);
            }
        }
        else
        {
            if (!gp->discIsEjected)
            {
                OSResumeThread(pMainThread);
                func_802f54a0(func_802f4d0c(), 1.0f, 100);
                suspended = false;
            }
        }

        if (gp->discIsEjected)
        {
            DEMOBeforeRender();
            if (msgId != 0)
            {
                const char * msg = romFontGetMessage(msgId);
                s32 width = (s32) (f32) romFontGetWidth(msg);
                Mtx44 mtx;
                if (isWide)
                {
                    C_MTXOrtho(mtx, 228.0f, -228.0f, -416.0f, 416.0f, 1.0f, 1000.0f);
                    GXSetProjection(mtx, GX_ORTHOGRAPHIC);
                }
                else
                {
                    C_MTXOrtho(mtx, 228.0f, -228.0f, -304.0f, 304.0f, 1.0f, 1000.0f);
                    GXSetProjection(mtx, GX_ORTHOGRAPHIC);
                }
                GXColor color = { 0xff, 0xff, 0xff, 0xff };
                romFontPrintGX((f32) (-width) / 2.0f, 60.0f, 1.0f, &color, msg);
            }
            DEMODoneRender();
            wpadMain();
            spmarioResetCheck(true);
        }

        VIWaitForRetrace();
    }
}

static void wiiRumbleCheck()
{
    u32 disable[4] = { 0, 0, 0, 0 };
    OSTime now = OSGetTime();

    for (s32 i = 0; i < 4; i++)
    {
        if (gp->unknown_0x1a84[0x54 + i] == 0)
        {
            if ((u8) wpadGetRumbleStatus(i) == 1)
            {
                if (gp->unknown_0x1a84[0x2c + i] == 0)
                {
                    gp->unknown_0x1a84[0x2c + i] = 1;
                    ((OSTime *) (gp->unknown_0x1a84 + 0x34))[i] = now;
                }
                if (OSTicksToMilliseconds((OSTime) (s32) ((u32) now - (u32) ((OSTime *) (gp->unknown_0x1a84 + 0x34))[i])) > 30000)
                {
                    if (gp->unknown_0x1a84[0x58 + i] == 0)
                    {
                        gp->unknown_0x1a84[0x58 + i] = 1;
                        gp->unknown_0x1a84[0x54 + i] = 1;
                        ((OSTime *) (gp->unknown_0x1a84 + 0x5c))[i] = now;
                    }
                }
                lbl_80528370[i] = 0;
            }
            else if (gp->unknown_0x1a84[0x2c + i] != 0)
            {
                if (lbl_80528370[i] == 0)
                {
                    lbl_80528370[i] = 1;
                    lbl_80528380[i] = now;
                }
                if (lbl_80528370[i] != 0)
                {
                    if (OSTicksToMilliseconds((OSTime) (s32) ((u32) now - (u32) lbl_80528380[i])) > 100)
                    {
                        lbl_80528370[i] = 0;
                        gp->unknown_0x1a84[0x2c + i] = 0;
                    }
                }
            }
        }
        else
        {
            if (OSTicksToMilliseconds((OSTime) (s32) ((u32) now - (u32) ((OSTime *) (gp->unknown_0x1a84 + 0x5c))[i])) > 30000)
            {
                gp->unknown_0x1a84[0x58 + i] = 0;
                gp->unknown_0x1a84[0x54 + i] = 0;
                gp->unknown_0x1a84[0x2c + i] = 0;
            }
            disable[i] = 1;
        }

        if (gp->discIsEjected != 0)
            disable[i] = 1;
        if (func_80242198())
            disable[i] = 1;
        if ((u32) _spmarioSystemLevel > 1)
            disable[i] = 1;

        if (disable[i] != 0)
            gp->disableRumble[i] = true;
        else
            gp->disableRumble[i] = false;
    }
}

void resetButtonRestart()
{
    doResetButtonRestart = true;
}

void shutdownConsole()
{
    doShutdown = true;
}

void homeButtonRestart()
{
    doHomeButtonRestart = true;
}

void returnToWiiMenu()
{
    doReturnToMenu = true;
}
}
