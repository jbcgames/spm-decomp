#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef void (*DVDLowCallback)(u32 intType);
typedef s32 (*IPCIoctlCallback)(s32 result, void *arg);

typedef struct DVDLowContext {
    DVDLowCallback callback;
    u32 callbackType;
    u8 inUse;
    u32 contextMagic;
    u32 contextNum;
    u32 pad[3];
} DVDLowContext;

typedef struct DVDLowDiCommand {
    u8 theCommand;
    u8 pad1;
    u8 pad2;
    u8 pad3;
    u32 arg[7];
} DVDLowDiCommand;

typedef struct IOSIoVector {
    void *base;
    u32 length;
} IOSIoVector;

extern void OSReport(const char *fmt, ...);
extern char *strncpy(char *dst, const char *src, u32 n);
extern s32 IPCCltInit(void);
extern void *IPCGetBufferLo(void);
extern void *IPCGetBufferHi(void);
extern void IPCSetBufferLo(void *lo);
extern s32 IOS_Open(const char *path, u32 flags);
extern s32 IOS_IoctlAsync(s32 fd, s32 ioctl, void *in, u32 inLen, void *out, u32 outLen, IPCIoctlCallback cb, void *cbArg);
extern s32 IOS_IoctlvAsync(s32 fd, s32 ioctl, u32 inCount, u32 outCount, IOSIoVector *vecs, IPCIoctlCallback cb, void *cbArg);

s32 doTransactionCallback(s32 result, void *arg);
s32 doCoverCallback(s32 result, void *arg);
BOOL DVDLowInit(void);
BOOL DVDLowReadDiskId(void *diskID, DVDLowCallback callback);
BOOL DVDLowOpenPartition(u32 partitionWordOffset, const void *eTicket, u32 numCertBytes, const void *certificates, void *tmd, DVDLowCallback callback);
BOOL DVDLowClosePartition(DVDLowCallback callback);
BOOL DVDLowUnencryptedRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback);
BOOL DVDLowStopMotor(BOOL eject, BOOL saving, DVDLowCallback callback);
BOOL DVDLowInquiry(void *info, DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowSetSpinupFlag(u32 spinUp);
BOOL DVDLowReset(DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
BOOL DVDLowSetMaxRotation(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 wordOffset, DVDLowCallback callback);
u32 DVDLowGetCoverRegister(void);
BOOL DVDLowPrepareCoverRegister(DVDLowCallback callback);
u32 DVDLowGetImmBufferReg(void);
BOOL DVDLowUnmaskStatusInterrupts(void);
BOOL DVDLowMaskCoverInterrupt(void);
BOOL DVDLowClearCoverInterrupt(DVDLowCallback callback);
BOOL __DVDLowTestAlarm(const void *alarm);
void __pad_str1(void);
void __pad_str2(void);
void __pad_str3(void);
void __pad_str4(void);

static DVDLowContext dvdContexts[4] __attribute__((aligned(32)));
static u32 diRegValCache[8] __attribute__((aligned(32)));
static u32 coverRegister[8] __attribute__((aligned(32)));
static IOSIoVector ioVec[5] __attribute__((aligned(32)));
static u32 lastTicketError[8] __attribute__((aligned(32)));
void *__order_bss(void);
void *__order_bss(void) { return dvdContexts; }

static char devDiStr[] = "/dev/di";

static u8 requestInProgress;
static u8 callbackInProgress;
static s32 DiFD = -1;
static int freeCommandBuf;
static int freeDvdContext;
static u8 contextInited;
static u8 driverInited;
static u32 spinUpValue;
static u32 lastReadSize;
static char *pathBuf;
static DVDLowDiCommand *diCommand;
static u8 breakRequested;

static inline void *ddrAllocAligned32(int size) {
    void *low;
    void *high;

    low = IPCGetBufferLo();
    high = IPCGetBufferHi();
    if (((u32)low & 0x1F) != 0) {
        low = (void *)(((u32)low + 0x1F) & 0x1F);
    }
    if ((u32)low + size > (u32)high) {
        OSReport("(ddrAllocAligned32) Not enough space to allocate %d bytes\n", size);
    }
    IPCSetBufferLo((void *)((u32)low + size));
    return low;
}

static inline BOOL allocateStructures(void) {
    diCommand = (DVDLowDiCommand *)ddrAllocAligned32(sizeof(DVDLowDiCommand) * 4);
    if (diCommand == NULL) {
        OSReport("Allocation of diCommand blocks failed\n");
        return FALSE;
    }
    pathBuf = (char *)ddrAllocAligned32(32);
    if (pathBuf == NULL) {
        OSReport("Allocation of pathBuf failed\n");
        return FALSE;
    }
    return TRUE;
}

static inline void initDvdContexts(void) {
    u32 i;
    for (i = 0; i < 4; i++) {
        dvdContexts[i].callback = NULL;
        dvdContexts[i].callbackType = 0;
        dvdContexts[i].inUse = 0;
        dvdContexts[i].contextMagic = 0xFEEBDAED;
        dvdContexts[i].contextNum = i;
    }
    freeDvdContext = 0;
}

static inline DVDLowContext *newContext(DVDLowCallback callback, u32 type) {
    int returnIndex;

    if ((u32)(dvdContexts[freeDvdContext].inUse != 0) == 1u) {
        OSReport("(newContext) ERROR: freeDvdContext.inUse (#%d) is true\n", freeDvdContext);
        OSReport("(newContext) Now spinning in infinite loop\n");
        while (1) {
        }
    }
    if (dvdContexts[freeDvdContext].contextMagic != 0xFEEBDAED) {
        OSReport("(newContext) Something overwrote the context magic - spinning \n");
        while (1) {
        }
    }
    dvdContexts[freeDvdContext].callback = callback;
    dvdContexts[freeDvdContext].callbackType = type;
    dvdContexts[freeDvdContext].inUse = 1;
    returnIndex = freeDvdContext;
    freeDvdContext++;
    if (freeDvdContext >= 4) {
        freeDvdContext = 0;
    }
    return &dvdContexts[returnIndex];
}

static inline void nextCommandBuf(int *bufNum) {
    (*bufNum)++;
    if (*bufNum >= 4) {
        *bufNum = 0;
    }
}

s32 doTransactionCallback(s32 result, void *arg) {
    DVDLowContext *dvdContext = (DVDLowContext *)arg;

    if (dvdContext->contextMagic != 0xFEEBDAED) {
        OSReport("(doTransactionCallback) Error - context mangled!\n");
        dvdContext->contextMagic = 0xFEEBDAED;
        goto end;
    }

    requestInProgress = 0;
    if (dvdContext->callback != NULL) {
        int callbackType = (int)result;
        callbackInProgress = 1;
        if (breakRequested == 1) {
            breakRequested = 0;
            callbackType |= 8;
        }
        if ((callbackType & 1) != 0) {
            lastReadSize = 0;
        }
        dvdContext->callback((u32)callbackType);
        callbackInProgress = 0;
    }

end:
    dvdContext->inUse = 0;
    return 0;
}

s32 doCoverCallback(s32 result, void *arg) {
    DVDLowContext *dvdContext = (DVDLowContext *)arg;

    requestInProgress = 0;
    diRegValCache[1] = coverRegister[0];
    if (dvdContext->contextMagic != 0xFEEBDAED) {
        OSReport("(doCoverCallback) Error - context mangled!\n");
        dvdContext->contextMagic = 0xFEEBDAED;
        goto end;
    }

    if (dvdContext->callback != NULL) {
        int callbackType = (int)result;
        callbackInProgress = 1;
        if (breakRequested == 1) {
            breakRequested = 0;
            callbackType |= 8;
        }
        dvdContext->callback((u32)callbackType);
        callbackInProgress = 0;
    }

end:
    dvdContext->inUse = 0;
    return 0;
}

BOOL DVDLowInit(void) {
    s32 retVal;

    if (!driverInited) {
        driverInited = 1;
        retVal = IPCCltInit();
        if (retVal != 0) {
            OSReport("IPCCltInit returned error: %d\n", retVal);
            return FALSE;
        }
        if (!allocateStructures()) {
            return FALSE;
        }
        if (!contextInited) {
            initDvdContexts();
            contextInited = 1;
        }
    }

    strncpy(pathBuf, devDiStr, 32);
    DiFD = IOS_Open(pathBuf, 0);
    if (DiFD >= 0) {
        return TRUE;
    }

    switch (DiFD) {
        case -6:
            OSReport("(DVDLowInit) Error: IOS_Open failed - pathname '/dev/di' does not exist\n");
            return FALSE;
        case -1:
            OSReport("(DVDLowInit) Error: IOS_Open failed - calling thread lacks permission\n");
            return FALSE;
        case -5:
            OSReport("(DVDLowInit) Error: IOS_Open failed - connection limit has been reached\n");
            return FALSE;
        default:
            OSReport("(DVDLowInit) IOS_Open failed, errorcode = %d\n", DiFD);
            return FALSE;
    }
}

BOOL DVDLowReadDiskId(void *diskID, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    if (diskID == NULL) {
        OSReport("@@@@@@ WARNING - Calling DVDLowReadDiskId with NULL ptr\n");
    }
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x70;
    rv = IOS_IoctlAsync(DiFD, 0x70, &diCommand[freeCommandBuf], 0x20, diskID, 0x20, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowReadDiskID) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowOpenPartition(u32 partitionWordOffset, const void *eTicket, u32 numCertBytes, const void *certificates, void *tmd, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    if (eTicket != NULL && ((u32)eTicket & 0x1F) != 0) {
        OSReport("(DVDLowOpenPartition) eTicket memory is unaligned\n");
        return FALSE;
    }
    if (certificates != NULL && ((u32)certificates & 0x1F) != 0) {
        OSReport("(DVDLowOpenPartition) certificates memory is unaligned\n");
        return FALSE;
    }
    if (tmd != NULL && ((u32)tmd & 0x1F) != 0) {
        OSReport("(DVDLowOpenPartition) certificates memory is unaligned\n");
        return FALSE;
    }

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x8B;
    diCommand[freeCommandBuf].arg[0] = partitionWordOffset;

    ioVec[0].base = &diCommand[freeCommandBuf];
    ioVec[0].length = 0x20;
    ioVec[1].base = (void *)eTicket;
    if (eTicket == NULL) {
        ioVec[1].length = 0;
    } else {
        ioVec[1].length = 0x2A4;
    }
    ioVec[2].base = (void *)certificates;
    if (certificates == NULL) {
        ioVec[2].length = 0;
    } else {
        ioVec[2].length = numCertBytes;
    }
    ioVec[3].base = tmd;
    ioVec[3].length = 0x49E4;
    ioVec[4].base = lastTicketError;
    ioVec[4].length = 0x20;

    rv = IOS_IoctlvAsync(DiFD, 0x8B, 3, 2, ioVec, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowOpenPartition) IOS_IoctlvAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowClosePartition(DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x8C;
    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    rv = IOS_IoctlAsync(DiFD, 0x8C, &diCommand[freeCommandBuf], 0x20, NULL, 0, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowClosePartition) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowUnencryptedRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    lastReadSize = length;
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x8D;
    diCommand[freeCommandBuf].arg[0] = length;
    diCommand[freeCommandBuf].arg[1] = wordOffset;
    rv = IOS_IoctlAsync(DiFD, 0x8D, &diCommand[freeCommandBuf], 0x20, destAddr, length, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowUnencryptedRead) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowStopMotor(BOOL eject, BOOL saving, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0xE3;
    diCommand[freeCommandBuf].arg[0] = (u32)eject;
    diCommand[freeCommandBuf].arg[1] = (u32)saving;
    rv = IOS_IoctlAsync(DiFD, 0xE3, &diCommand[freeCommandBuf], 0x20, diRegValCache, 0x20, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowStopMotor) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

void __pad_str1(void) { OSReport("@@@ (DVDLowWaitForCoverClose) IOS_IoctlAsync returned error: %d\n", 0); }

BOOL DVDLowInquiry(void *info, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x12;
    rv = IOS_IoctlAsync(DiFD, 0x12, &diCommand[freeCommandBuf], 0x20, info, 0x20, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowInquiry) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowRequestError(DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0xE0;
    rv = IOS_IoctlAsync(DiFD, 0xE0, &diCommand[freeCommandBuf], 0x20, diRegValCache, 0x20, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowRequestError) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowSetSpinupFlag(u32 spinUp) {
    spinUpValue = spinUp;
    return TRUE;
}

void __pad_str2(void) {
    OSReport("(DVDLowSetSpinupFlag): Synch functions can't be called in callbacks\n");
    OSReport("@@@ (DVDLowNotifyReset) IOS_IoctlAsync returned error: %d\n", 0);
}

BOOL DVDLowReset(DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x8A;
    diCommand[freeCommandBuf].arg[0] = spinUpValue;
    rv = IOS_IoctlAsync(DiFD, 0x8A, &diCommand[freeCommandBuf], 0x20, NULL, 0, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowReset) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0xE4;
    diCommand[freeCommandBuf].arg[0] = (u32)enable;
    diCommand[freeCommandBuf].arg[1] = size;
    rv = IOS_IoctlAsync(DiFD, 0xE4, &diCommand[freeCommandBuf], 0x20, diRegValCache, 0x20, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowAudioBufferConfig) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

void __pad_str3(void) {
    OSReport("(DVDLowGetCoverStatus): Synch functions can't be called in callbacks\n");
    OSReport("@@@ (DVDLowGetCoverStatus) IOS_Ioctl returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDVD) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDVDConfig) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDvdCopyright) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDvdPhysical) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDvdDiscKey) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReportKey) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowOffset) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowStopLaser) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowReadDiskBca) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowSerMeasControl) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowRequestDiscStatus) IOS_IoctlAsync returned error: %d\n", 0);
    OSReport("@@@ (DVDLowRequestRetryNumber) IOS_IoctlAsync returned error: %d\n", 0);
}

BOOL DVDLowSetMaxRotation(u32 subcmd, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0xDD;
    diCommand[freeCommandBuf].arg[0] = (subcmd >> 16) & 3;
    rv = IOS_IoctlAsync(DiFD, 0xDD, &diCommand[freeCommandBuf], 0x20, NULL, 0, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowSetMaxRotation) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowRead(void *destAddr, u32 length, u32 wordOffset, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    if (((u32)destAddr & 0x1F) != 0) {
        OSReport("(DVDLowRead): ERROR - destAddr buffer is not 32 byte aligned\n");
        return FALSE;
    }
    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    lastReadSize = length;
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x71;
    diCommand[freeCommandBuf].arg[0] = length;
    diCommand[freeCommandBuf].arg[1] = wordOffset;
    rv = IOS_IoctlAsync(DiFD, 0x71, &diCommand[freeCommandBuf], 0x20, destAddr, length, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowRead) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL DVDLowSeek(u32 wordOffset, DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0xAB;
    diCommand[freeCommandBuf].arg[0] = wordOffset;
    rv = IOS_IoctlAsync(DiFD, 0xAB, &diCommand[freeCommandBuf], 0x20, NULL, 0, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowSeek) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

u32 DVDLowGetCoverRegister(void) {
    return diRegValCache[1];
}

void __pad_str4(void) {
    OSReport("(DVDLowGetCoverReg): Synch functions can't be called in callbacks\n");
    OSReport("@@@ (DVDLowGetCoverReg) IOS_Ioctl returned error: %d\n", 0);
}

BOOL DVDLowPrepareCoverRegister(DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x7A;
    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    rv = IOS_IoctlAsync(DiFD, 0x7A, &diCommand[freeCommandBuf], 0x20, coverRegister, 0x20, doCoverCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowPrepareCoverRegsiter) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

u32 DVDLowGetImmBufferReg(void) {
    return diRegValCache[0];
}

BOOL DVDLowUnmaskStatusInterrupts(void) {
    return TRUE;
}

BOOL DVDLowMaskCoverInterrupt(void) {
    return TRUE;
}

BOOL DVDLowClearCoverInterrupt(DVDLowCallback callback) {
    DVDLowContext *dvdContext;
    s32 rv;

    nextCommandBuf((int *)&freeCommandBuf);
    diCommand[freeCommandBuf].theCommand = 0x86;
    requestInProgress = 1;
    dvdContext = newContext(callback, 1);
    rv = IOS_IoctlAsync(DiFD, 0x86, &diCommand[freeCommandBuf], 0x20, NULL, 0, doTransactionCallback, dvdContext);
    if (rv != 0) {
        OSReport("@@@ (DVDLowClearCoverInterrupt) IOS_IoctlAsync returned error: %d\n", rv);
        dvdContext->inUse = 0;
        return FALSE;
    }
    return TRUE;
}

BOOL __DVDLowTestAlarm(const void *alarm) {
    (void)alarm;
    return FALSE;
}
