#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct OSIOSRev {
    u8 reserved;
    u8 idLo;
    u8 idHi;
    u8 verMajor;
    u8 verMinor;
    u8 buildDate[3];
} OSIOSRev;

typedef BOOL (*OSShutdownFunction)(BOOL pass, u32 event);
typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

typedef s32 (*IPCIoctlCallback)(s32 result, void *arg);

extern void __OSGetIOSRev(OSIOSRev *rev);
extern void OSReport(const char *fmt, ...);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
extern s64 __OSGetSystemTime(void);
extern s64 OSGetTime(void);
extern u32 SCCheckStatus(void);
extern u32 SCGetCounterBias(void);
extern void *OSGetCurrentThread(void);
extern s32 IOS_Open(const char *path, u32 mode);
extern s32 IOS_Close(s32 fd);
extern s32 IOS_Ioctl(s32 fd, s32 ioctl, void *inBuf, u32 inLen, void *outBuf, u32 outLen);
extern s32 IOS_IoctlAsync(s32 fd, s32 ioctl, void *inBuf, u32 inLen, void *outBuf, u32 outLen, IPCIoctlCallback cb, void *arg);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)

static OSShutdownFunctionInfo ShutdownFuncInfo;
static u32 NWC24SuspendOutBuf[8] __attribute__((aligned(32)));
static u32 NWC24ShutdownInBuf[8] __attribute__((aligned(32)));
static u32 NWC24ShutdownOutBuf[8] __attribute__((aligned(32)));
static u32 NWC24RtcInBuf[8] __attribute__((aligned(32)));
static u32 NWC24RtcOutBuf[8] __attribute__((aligned(32)));

static s32 NWC24iFd = -1;
static s32 NWC24iRetryCount;
static s32 NWC24iAsyncBusy;
static s64 NWC24iLastSyncTime;
static s32 NWC24iShutdownStarted;
static s32 NWC24iShutdownResult;

void __OSInitNet(void);
__declspec(weak) s32 NWC24iPrepareShutdown(void);
__declspec(weak) s32 NWC24iSynchronizeRtcCounter(void);
__declspec(weak) s32 NWC24SuspendScheduler(void);
s32 NWC24iRequestShutdown(u32 event, s32 *resultOut);
BOOL NWC24Shutdown_(BOOL pass, u32 event);
s32 NWC24iSetRtcCounter_(u32 rtcCounter);
s32 CallbackAsyncIpc(s32 result, void *arg);

#pragma dont_inline on
void __OSInitNet(void) {
    s32 ret;
    OSIOSRev rev;

    __OSGetIOSRev(&rev);
    if (rev.idLo <= 4 || rev.idLo == 9) {
        return;
    }

    ret = NWC24iPrepareShutdown();
    if (ret != 0) {
        if (ret < 0) {
            OSReport("Failed to register network shutdown function. %d\n", ret);
        }
        ret = NWC24SuspendScheduler();
        if (ret < 0) {
            OSReport("Failed to suspend the WiiConnect24 scheduler. %d\n", ret);
        }
    }

    ret = NWC24iSynchronizeRtcCounter();
    if (ret != 0) {
        OSReport("Failed to synchronize time with network resource managers. %d\n", ret);
    }
}

__declspec(weak) s32 NWC24iPrepareShutdown(void) {
    s32 ret = 0;

    ShutdownFuncInfo.func = NWC24Shutdown_;
    ShutdownFuncInfo.priority = 110;
    OSRegisterShutdownFunction(&ShutdownFuncInfo);

    if (NWC24iFd < 0) {
        if (&NWC24iFd == NULL) {
            ret = -3;
        } else {
            s32 fd = IOS_Open("/dev/net/kd/request", 1);
            NWC24iFd = fd;
            if (fd < 0) {
                if (fd == -6) {
                    ret = -29;
                } else {
                    ret = -42;
                }
            } else {
                ret = 0;
            }
        }
    }
    NWC24iRetryCount = 5;
    if (ret == 0) {
        ret = 1;
    }
    return ret;
}

__declspec(weak) s32 NWC24iSynchronizeRtcCounter(void) {
    s32 ret;
    u32 rtc;

    if (NWC24iLastSyncTime == 0 || __OSGetSystemTime() > NWC24iLastSyncTime + (s64)((OS_BUS_CLOCK / 4) * 60)) {
        for (;;) {
            u32 status = SCCheckStatus();
            if (status == 2) {
                ret = -1;
                break;
            }
            if (status == 0) {
                u32 bias = SCGetCounterBias();
                rtc = (u32)((OSGetTime() / (OS_BUS_CLOCK / 4)) - bias);
                ret = 0;
                break;
            }
        }

        if (ret != 0) {
            return ret;
        }
        NWC24iLastSyncTime = __OSGetSystemTime();
        return NWC24iSetRtcCounter_(rtc);
    }
    return 0;
}

__declspec(weak) s32 NWC24SuspendScheduler(void) {
    s32 ret;
    s32 fd;

    ret = (OSGetCurrentThread() == NULL) ? -1 : 0;
    if (ret < 0) {
        return ret;
    }

    fd = IOS_Open("/dev/net/kd/request", 0);
    if (fd < 0) {
        ret = (fd == -6) ? -29 : -42;
    } else {
        ret = 0;
    }

    if (ret >= 0) {
        s32 closeRet;
        ret = (IOS_Ioctl(fd, 1, NULL, 0, NWC24SuspendOutBuf, 0x20) < 0) ? -42 : 0;
        if (ret >= 0) {
            ret = (s32)NWC24SuspendOutBuf[0];
        }
        closeRet = (IOS_Close(fd) < 0) ? -42 : 0;
        if (closeRet < 0) {
            ret = closeRet;
        }
    }
    return ret;
}

s32 NWC24iRequestShutdown(u32 event, s32 *resultOut) {
    NWC24ShutdownInBuf[0] = event;
    if (IOS_IoctlAsync(NWC24iFd, 0x28, NWC24ShutdownInBuf, 0x20, NWC24ShutdownOutBuf, 0x20, CallbackAsyncIpc, resultOut) < 0) {
        return -42;
    }
    NWC24iAsyncBusy = 1;
    return 0;
}

BOOL NWC24Shutdown_(BOOL pass, u32 event) {
    if (pass) {
        return TRUE;
    }

    if (NWC24iShutdownStarted) {
        if (NWC24iAsyncBusy) {
            return FALSE;
        }
        if (NWC24iShutdownResult >= 0) {
            return TRUE;
        }
        if (NWC24iRetryCount > 0) {
            NWC24iShutdownStarted = FALSE;
            NWC24iRetryCount--;
        } else {
            OSReport("NWC24Shutdown_: Give up!\n");
            return TRUE;
        }
    } else {
        if (NWC24iRequestShutdown(event, &NWC24iShutdownResult) >= 0) {
            NWC24iShutdownStarted = TRUE;
        }
    }
    return FALSE;
}

s32 NWC24iSetRtcCounter_(u32 rtcCounter) {
    s32 ret;
    s32 fd;

    ret = (OSGetCurrentThread() == NULL) ? -1 : 0;
    if (ret < 0) {
        return ret;
    }

    fd = IOS_Open("/dev/net/kd/time", 0);
    if (fd < 0) {
        ret = (fd == -6) ? -29 : -42;
    } else {
        ret = 0;
    }

    if (ret >= 0) {
        s32 closeRet;
        NWC24RtcInBuf[0] = rtcCounter;
        ret = (IOS_Ioctl(fd, 0x17, NWC24RtcInBuf, 0x20, NWC24RtcOutBuf, 0x20) < 0) ? -42 : 0;
        if (ret >= 0) {
            ret = (s32)NWC24RtcOutBuf[0];
        }
        closeRet = (IOS_Close(fd) < 0) ? -42 : 0;
        if (ret >= 0) {
            ret = closeRet;
        }
    }
    return ret;
}

s32 CallbackAsyncIpc(s32 result, void *arg) {
    if (arg != NULL) {
        *(s32 *)arg = result;
    }
    NWC24iAsyncBusy = 0;
    return 0;
}
