#include <common.h>

typedef s32 (*OSShutdownFunction)(s32 pass, u32 event);

typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

typedef struct OSShutdownFunctionQueue {
    OSShutdownFunctionInfo *head;
    OSShutdownFunctionInfo *tail;
} OSShutdownFunctionQueue;

typedef struct OSStateFlags {
    u32 checkSum;
    u8 lastBootApp;
    u8 lastShutdown;
    u8 lastDiscState;
    u8 menuMode;
    u8 reserved[24];
} OSStateFlags;

typedef struct SCIdleModeInfo {
    u8 standby;
    u8 led;
} SCIdleModeInfo;

typedef struct OSThread {
    u8 pad0[0x2C8];
    u16 state;
    u8 pad1[0x32];
    struct OSThread *nextActive;
} OSThread;

typedef struct OSRebootParams {
    u32 valid;
    u32 restartCode;
} OSRebootParams;

extern s32 OSDisableInterrupts(void);
extern void OSSetArenaLo(void *addr);
extern void OSSetArenaHi(void *addr);
extern void __OSBootDol(u32 doloffset, u32 restartCode, const char **argv);
extern s32 __OSSyncSram(void);
extern void __OSStopAudioSystem(void);
extern s32 __PADDisableRecalibration(s32 disable);
extern void LCDisable(void);
extern void OSCancelThread(OSThread *thread);
extern void *memset(void *dst, s32 val, u32 n);
extern void SCInit(void);
extern u32 SCCheckStatus(void);
extern s32 SCGetIdleMode(SCIdleModeInfo *mode);
extern void __OSStopPlayRecord(void);
extern void __OSUnregisterStateEvent(void);
extern void __DVDPrepareReset(void);
extern s32 __OSReadStateFlags(OSStateFlags *state);
extern u32 __DVDGetCoverStatus(void);
extern s32 __OSGetRTCFlags(u32 *flags);
extern s32 __OSClearRTCFlags(void);
extern s32 __OSWriteStateFlags(OSStateFlags *state);
extern void __OSGetIOSRev(void *rev);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSLaunchMenu(void);
extern void __OSShutdownToSBY(void);
extern void *OSAllocFromMEM1ArenaLo(u32 size, u32 align);
extern s32 __OSReadNandbootInfo(void *info);
extern s32 __OSWriteNandbootInfo(void *info);
extern void __OSRelaunchTitle(void);
extern u8 OSGetAppType(void);
extern void __OSHotReset(void);
extern void __VISetRGBModeImm(void);
extern void OSPanic(const char *file, s32 line, const char *msg, ...);

extern OSRebootParams __OSRebootParams;

static OSShutdownFunctionQueue ShutdownFunctionQueue;
static u32 bootThisDol;
static void *SaveStart;
static void *SaveEnd;

void __OSReboot(u32 resetCode, u32 bootDol);
void OSGetSaveRegion(void **start, void **end);
void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
s32 __OSCallShutdownFunctions(s32 pass, u32 event);
void __OSShutdownDevices(u32 event);
void OSShutdownSystem(void);
void __OSRebootForNANDAPP(u32 resetCode);
void OSRestart(u32 resetCode);
void OSReturnToMenu(void);
void __OSReturnToMenuForError(void);
u32 OSGetResetCode(void);
void OSResetSystem(s32 reset, u32 resetCode, s32 forceMenu);

void __OSReboot(u32 resetCode, u32 bootDol) {
    const char *argv = NULL;
    OSDisableInterrupts();
    OSSetArenaLo((void *)0x81280000);
    OSSetArenaHi((void *)0x812F0000);
    __OSBootDol(bootDol, resetCode | 0x80000000, &argv);
}

void OSGetSaveRegion(void **start, void **end) {
    *start = SaveStart;
    *end = SaveEnd;
}

void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info) {
    OSShutdownFunctionInfo *tmp;
    OSShutdownFunctionInfo *prev;
    OSShutdownFunctionInfo *tail;

    for (tmp = ShutdownFunctionQueue.head; tmp != NULL && tmp->priority <= info->priority; tmp = tmp->next) {}

    if (tmp == NULL) {
        tail = ShutdownFunctionQueue.tail;
        if (tail == NULL) {
            ShutdownFunctionQueue.head = info;
        } else {
            tail->next = info;
        }
        info->prev = tail;
        info->next = NULL;
        ShutdownFunctionQueue.tail = info;
        return;
    }

    info->next = tmp;
    prev = tmp->prev;
    tmp->prev = info;
    info->prev = prev;
    if (prev == NULL) {
        ShutdownFunctionQueue.head = info;
        return;
    }
    prev->next = info;
}

s32 __OSCallShutdownFunctions(s32 pass, u32 event) {
    OSShutdownFunctionInfo *info;
    u32 priority = 0;
    s32 err = 0;

    for (info = ShutdownFunctionQueue.head; info != NULL; info = info->next) {
        if (err && priority != info->priority) {
            break;
        }
        err |= !info->func(pass, event);
        priority = info->priority;
    }

    err |= !__OSSyncSram();
    return !err;
}

void __OSShutdownDevices(u32 event) {
    OSThread *thread;
    OSThread *next;
    s32 disableRecalibration;
    s32 doRecalibration;

    switch (event) {
        case 0:
        case 4:
        case 5:
        case 6:
            doRecalibration = 0;
            break;
        default:
            doRecalibration = 1;
            break;
    }

    __OSStopAudioSystem();
    if (!doRecalibration) {
        disableRecalibration = __PADDisableRecalibration(1);
    }

    while (!__OSCallShutdownFunctions(0, event)) {}
    while (!__OSSyncSram()) {}

    OSDisableInterrupts();
    __OSCallShutdownFunctions(1, event);
    LCDisable();

    if (!doRecalibration) {
        __PADDisableRecalibration(disableRecalibration);
    }

    for (thread = *(OSThread **)0x800000DC; thread != NULL; thread = next) {
        next = thread->nextActive;
        switch (thread->state) {
            case 1:
            case 4:
                OSCancelThread(thread);
                break;
        }
    }
}

void OSShutdownSystem(void) {
    SCIdleModeInfo mode;
    OSStateFlags state;
    u8 iosRev[8];
    u32 rtcFlags;

    memset(&mode, 0, sizeof(mode));
    SCInit();
    while (SCCheckStatus() == 1) {}
    SCGetIdleMode(&mode);

    __OSStopPlayRecord();
    __OSUnregisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&state);

    if (__DVDGetCoverStatus() != 2) {
        state.lastDiscState = 3;
    } else if (state.lastDiscState != 1 || (__OSGetRTCFlags(&rtcFlags) && rtcFlags)) {
        state.lastDiscState = 2;
    } else {
        state.lastDiscState = 1;
    }

    if (mode.standby == 1) {
        state.lastShutdown = 5;
    } else {
        state.lastShutdown = 1;
    }

    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);
    __OSGetIOSRev(iosRev);

    if (mode.standby == 1) {
        OSDisableScheduler();
        __OSShutdownDevices(5);
        OSEnableScheduler();
        __OSLaunchMenu();
    } else {
        OSDisableScheduler();
        __OSShutdownDevices(2);
        __OSShutdownToSBY();
    }
}

void __OSRebootForNANDAPP(u32 resetCode) {
    u32 *info;
    OSStateFlags state;

    OSSetArenaLo((void *)0x81280000);
    OSSetArenaHi((void *)0x812F0000);

    info = (u32 *)OSAllocFromMEM1ArenaLo(0x1020, 0x20);
    memset(info, 0, 0x1020);
    __OSReadNandbootInfo(info);
    info[2] = 1;
    info[3] = resetCode | 0x80000000;
    __OSWriteNandbootInfo(info);

    if (__OSReadStateFlags(&state)) {
        state.lastShutdown = 3;
        __OSWriteStateFlags(&state);
    }

    OSDisableScheduler();
    __OSShutdownDevices(4);
    OSEnableScheduler();
    __OSRelaunchTitle();
}

void OSRestart(u32 resetCode) {
    u8 appType = OSGetAppType();
    __OSStopPlayRecord();
    __OSUnregisterStateEvent();

    if (appType == 0x81) {
        __OSRebootForNANDAPP(resetCode);
    } else if (appType == 0x80) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        __OSReboot(resetCode, bootThisDol);
    }

    OSDisableScheduler();
    __OSShutdownDevices(1);
    __OSHotReset();
}

void OSReturnToMenu(void) {
    OSStateFlags state;
    u32 rtcFlags;

    __OSStopPlayRecord();
    __OSUnregisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&state);

    if (__DVDGetCoverStatus() != 2) {
        state.lastDiscState = 3;
    } else if (state.lastDiscState != 1 || (__OSGetRTCFlags(&rtcFlags) && rtcFlags)) {
        state.lastDiscState = 2;
    } else {
        state.lastDiscState = 1;
    }

    state.lastShutdown = 3;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);

    OSDisableScheduler();
    __OSShutdownDevices(5);
    OSEnableScheduler();
    __OSLaunchMenu();

    OSDisableScheduler();
    __VISetRGBModeImm();
    __OSHotReset();

    OSPanic("OSReset.c", 843, "OSReturnToMenu(): Falied to boot system menu\n");
}

void __OSReturnToMenuForError(void) {
    OSStateFlags state;

    __OSReadStateFlags(&state);
    state.lastDiscState = 2;
    state.lastShutdown = 3;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);

    __OSLaunchMenu();
    OSDisableScheduler();
    __VISetRGBModeImm();
    __OSHotReset();

    OSPanic("OSReset.c", 869, "__OSReturnToMenuForError(): Falied to boot system menu\n");
}

u32 OSGetResetCode(void) {
    if (__OSRebootParams.valid != 0) {
        return __OSRebootParams.restartCode | 0x80000000;
    }
    return (*(volatile u32 *)0xCC003024) >> 3;
}

void OSResetSystem(s32 reset, u32 resetCode, s32 forceMenu) {
    (void)reset;
    (void)resetCode;
    (void)forceMenu;
    OSPanic("OSReset.c", 1020, "OSResetSystem() is obsoleted. It doesn't work any longer.\n");
}
