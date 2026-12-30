#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef void (*OSStateCallback)(void);
typedef s32 (*IPCIoctlCallback)(s32 result, void *arg);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void ICFlashInvalidate(void);
extern void OSPanic(const char *file, int line, const char *fmt, ...);
extern s32 IOS_Open(const char *path, u32 mode);
extern s32 IOS_Ioctl(s32 fd, s32 ioctl, void *inBuf, u32 inLen, void *outBuf, u32 outLen);
extern s32 IOS_IoctlAsync(s32 fd, s32 ioctl, void *inBuf, u32 inLen, void *outBuf, u32 outLen, IPCIoctlCallback cb, void *arg);

static u32 StmEhInBuf[8] __attribute__((aligned(32)));
static u32 StmEhOutBuf[8] __attribute__((aligned(32)));
static u32 StmImInBuf[8] __attribute__((aligned(32)));
static u32 StmImOutBuf[8] __attribute__((aligned(32)));
static u32 StmVdInBuf[8] __attribute__((aligned(32)));
static u32 StmVdOutBuf[8] __attribute__((aligned(32)));

static s32 ResetDown;
static s32 StmReady;
static s32 StmImDesc;
static s32 StmEhDesc;
static s32 StmEhRegistered;
static s32 StmVdInUse;
static OSStateCallback PowerCallback;
static OSStateCallback ResetCallback;

static void __OSDefaultResetCallback(void);
static void __OSDefaultPowerCallback(void);
static s32 __OSStateEventHandler(s32 result, void *arg);
static void __OSRegisterStateEvent(void);
OSStateCallback OSSetResetCallback(OSStateCallback callback);
OSStateCallback OSSetPowerCallback(OSStateCallback callback);
s32 __OSInitSTM(void);
void __OSShutdownToSBY(void);
void __OSHotReset(void);
s32 __OSSetVIForceDimming(BOOL isDimm, u32 yShift, u32 xShift);
s32 __OSUnregisterStateEvent(void);
s32 __OSVIDimReplyHandler(s32 result, void *arg);

static void __OSRegisterStateEvent(void) {
    BOOL enabled = OSDisableInterrupts();
    if (IOS_IoctlAsync(StmEhDesc, 0x1000, StmEhInBuf, 0x20, StmEhOutBuf, 0x20, __OSStateEventHandler, NULL) == 0) {
        StmEhRegistered = TRUE;
    } else {
        StmEhRegistered = FALSE;
    }
    OSRestoreInterrupts(enabled);
}

OSStateCallback OSSetResetCallback(OSStateCallback callback) {
    BOOL enabled;
    OSStateCallback prev;

    enabled = OSDisableInterrupts();
    prev = ResetCallback;
    ResetCallback = callback;
    if (!StmEhRegistered) {
        __OSRegisterStateEvent();
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

OSStateCallback OSSetPowerCallback(OSStateCallback callback) {
    BOOL enabled;
    OSStateCallback prev;

    enabled = OSDisableInterrupts();
    prev = PowerCallback;
    PowerCallback = callback;
    if (!StmEhRegistered) {
        __OSRegisterStateEvent();
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

s32 __OSInitSTM(void) {
    PowerCallback = __OSDefaultPowerCallback;
    ResetCallback = __OSDefaultResetCallback;
    ResetDown = FALSE;
    if (StmReady) {
        return TRUE;
    }
    StmVdInUse = FALSE;
    StmImDesc = IOS_Open("/dev/stm/immediate", 0);
    if (StmImDesc < 0) {
        StmReady = FALSE;
        return FALSE;
    }
    StmEhDesc = IOS_Open("/dev/stm/eventhook", 0);
    if (StmEhDesc < 0) {
        StmReady = FALSE;
        return FALSE;
    }
    __OSRegisterStateEvent();
    StmReady = TRUE;
    return TRUE;
}

void __OSShutdownToSBY(void) {
    *(volatile u16 *)0xCC002002 = 0;
    if (!StmReady) {
        OSPanic("OSStateTM.c", 0x114, "Error: The firmware doesn't support shutdown feature.\n");
    }
    StmImInBuf[0] = 0;
    IOS_Ioctl(StmImDesc, 0x2003, StmImInBuf, 0x20, StmImOutBuf, 0x20);
    OSDisableInterrupts();
    ICFlashInvalidate();
    for (;;) {
    }
}

void __OSHotReset(void) {
    *(volatile u16 *)0xCC002002 = 0;
    if (!StmReady) {
        OSPanic("OSStateTM.c", 0x154, "Error: The firmware doesn't support reboot feature.\n");
    }
    IOS_Ioctl(StmImDesc, 0x2001, StmImInBuf, 0x20, StmImOutBuf, 0x20);
    OSDisableInterrupts();
    ICFlashInvalidate();
    for (;;) {
    }
}

s32 __OSSetVIForceDimming(BOOL isDimm, u32 yShift, u32 xShift) {
    BOOL enabled;
    s32 ret;

    if (!StmReady) {
        return -10;
    }
    enabled = OSDisableInterrupts();
    if (StmVdInUse) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    StmVdInUse = TRUE;
    OSRestoreInterrupts(enabled);

    StmVdInBuf[0] = ((u32)isDimm << 7) | (xShift | ((u32)yShift << 3));
    StmVdInBuf[1] = 0;
    StmVdInBuf[2] = 0;
    StmVdInBuf[3] = 0;
    StmVdInBuf[4] = 0;
    StmVdInBuf[5] = 0xFFFFFFFF;
    StmVdInBuf[6] = 0xFFFF0000;
    StmVdInBuf[7] = 0;

    ret = IOS_IoctlAsync(StmImDesc, 0x5001, StmVdInBuf, 0x20, StmVdOutBuf, 0x20, __OSVIDimReplyHandler, NULL);
    if (ret != 0) {
        return ret;
    }
    return 1;
}

s32 __OSUnregisterStateEvent(void) {
    s32 ret;

    if (!StmEhRegistered) {
        return 0;
    }
    if (!StmReady) {
        return -6;
    }
    ret = IOS_Ioctl(StmImDesc, 0x3002, StmImInBuf, 0x20, StmImOutBuf, 0x20);
    if (ret == 0) {
        StmEhRegistered = FALSE;
    }
    return ret;
}

s32 __OSVIDimReplyHandler(s32 result, void *arg) {
    (void)result;
    (void)arg;
    StmVdInUse = FALSE;
    return 0;
}

static void __OSDefaultResetCallback(void) {
}

static void __OSDefaultPowerCallback(void) {
}

static s32 __OSStateEventHandler(s32 result, void *arg) {
    OSStateCallback cb;
    BOOL enabled;

    (void)arg;
    if (result != 0) {
        OSPanic("OSStateTM.c", 0x2EC, "Error on STM state event handler\n");
    }
    StmEhRegistered = FALSE;

    if (StmEhOutBuf[0] == 0x20000) {
        if ((*(volatile u32 *)0xCC003000 & 0x10000) == 0 ? TRUE : FALSE) {
            enabled = OSDisableInterrupts();
            ResetDown = TRUE;
            cb = ResetCallback;
            ResetCallback = __OSDefaultResetCallback;
            cb();
            OSRestoreInterrupts(enabled);
        }
        __OSRegisterStateEvent();
    }

    if (StmEhOutBuf[0] == 0x800) {
        enabled = OSDisableInterrupts();
        cb = PowerCallback;
        PowerCallback = __OSDefaultPowerCallback;
        cb();
        OSRestoreInterrupts(enabled);
    }

    return 0;
}
