#include <common.h>
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL ((void*)0)
#endif
extern void* memcpy(void* dst, const void* src, u32 n);
extern void* memset(void* dst, int val, u32 n);
extern int memcmp(const void* a, const void* b, u32 n);


typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCallback)(s32 result, DVDCommandBlock* block);
typedef void (*DVDLowCallback)(u32 intType);
typedef void (*DVDOptionalCommandChecker)(DVDCommandBlock* block, DVDLowCallback cb);
typedef void (*DVDState)(DVDCommandBlock* block);

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    u32 command;
    volatile s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    DVDCallback callback;
    void* userData;
};

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void* FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

typedef struct DVDCommandInfo {
    u32 command;
    u32 offset;
    u32 length;
    u32 intType;
    u32 tick;
} DVDCommandInfo;

typedef struct DVDErrorInfo {
    char gameName[4];
    u8 diskNumber;
    u8 gameVersion;
    u8 reserved0;
    u8 reserved1;
    u32 error;
    u32 dateTime;
    u32 status;
    u32 nextOffset;
    u32 lastOffset;
    DVDCommandInfo lastCommand[5];
} DVDErrorInfo;

typedef struct DVDPartitionInfo {
    u32 offset;
    u32 type;
} DVDPartitionInfo;

typedef struct DVDGameTOC {
    u32 numGamePartitions;
    u32 gamePartitionOffset;
    u32 numChannelPartitions;
    u32 channelPartitionOffset;
    u32 padding[4];
} DVDGameTOC;

typedef struct OSAlarm {
    void* handler;
    u32 tag;
    s64 fire;
    struct OSAlarm* prev;
    struct OSAlarm* next;
    s64 period;
    s64 start;
    void* userData;
} OSAlarm;

typedef struct OSContext OSContext;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);

typedef struct OSThreadQueue {
    void* head;
    void* tail;
} OSThreadQueue;

typedef struct OSBootInfo {
    u8 diskID[0x20];
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void* arenaLo;
    void* arenaHi;
    void* FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

extern const char* __DVDVersion;
extern u32 __OSInIPL;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern BOOL OSEnableInterrupts(void);
extern u32 OSGetTick(void);
extern s64 __OSGetSystemTime(void);
extern void OSRegisterVersion(const char* id);
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void OSSleepThread(OSThreadQueue* queue);
extern void OSWakeupThread(OSThreadQueue* queue);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, s64 tick, OSAlarmHandler handler);
extern void OSSetPeriodicAlarm(OSAlarm* alarm, s64 start, s64 period, OSAlarmHandler handler);
extern void OSCancelAlarm(OSAlarm* alarm);
extern void OSPanic(const char* file, s32 line, const char* msg, ...);
extern void DCInvalidateRange(void* addr, u32 nBytes);

extern BOOL DVDLowInit(void);
extern void __DVDFSInit(void);
extern void __DVDClearWaitingQueue(void);
extern BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock* block);
extern DVDCommandBlock* __DVDPopWaitingQueue(void);
extern BOOL __DVDCheckWaitingQueue(void);
extern DVDCommandBlock* __DVDGetNextWaitingQueue(void);
extern BOOL __DVDDequeueWaitingQueue(DVDCommandBlock* block);
extern void DVDLowUnmaskStatusInterrupts(void);
extern void DVDLowMaskCoverInterrupt(void);
extern BOOL DVDLowClearCoverInterrupt(DVDLowCallback callback);
extern BOOL DVDLowRead(void* addr, u32 length, u32 offset, DVDLowCallback callback);
extern BOOL DVDLowUnencryptedRead(void* addr, u32 length, u32 offset, DVDLowCallback callback);
extern BOOL DVDLowReadDiskId(void* id, DVDLowCallback callback);
extern BOOL DVDLowOpenPartition(u32 offset, void* ticket, u32 certsLen, void* certs, void* tmd, DVDLowCallback callback);
extern BOOL DVDLowClosePartition(DVDLowCallback callback);
extern BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
extern BOOL DVDLowStopMotor(BOOL eject, BOOL saving, DVDLowCallback callback);
extern BOOL DVDLowSetSpinupFlag(u32 flag);
extern BOOL DVDLowReset(DVDLowCallback callback);
extern BOOL DVDLowRequestError(DVDLowCallback callback);
extern u32 DVDLowGetImmBufferReg(void);
extern u32 DVDLowGetCoverRegister(void);
extern BOOL DVDLowPrepareCoverRegister(DVDLowCallback callback);
extern BOOL DVDLowSetMaxRotation(u32 subcmd, DVDLowCallback callback);
extern BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
extern BOOL DVDLowInquiry(void* info, DVDLowCallback callback);
extern BOOL __DVDLowTestAlarm(const OSAlarm* alarm);
extern BOOL DVDCompareDiskID(const void* id1, const void* id2);
extern void __DVDStoreErrorCode(u32 error, void (*cb)(s32, void*));
extern BOOL DVDSetAutoFatalMessaging(BOOL enable);
extern BOOL __DVDGetAutoFatalMessaging(void);
extern void __DVDPrintFatalMessage(void);

extern DVDErrorInfo __ErrorInfo;
extern OSThreadQueue __DVDThreadQueue;

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OSMillisecondsToTicks(msec) ((s64)((u32)(msec) * ((OS_BUS_CLOCK / 4) / 1000)))

static DVDBB2 BB2 __attribute__((aligned(32)));
static DVDCommandBlock DummyCommandBlock;
static OSAlarm FatalAlarm;
static OSAlarm CoverAlarm;
static u8 IDBuffer[0x20] __attribute__((aligned(32)));
static DVDGameTOC TocBuffer __attribute__((aligned(32)));
static DVDPartitionInfo PartitionInfo[8] __attribute__((aligned(32)));
static u8 TmdBuffer[0x4A00] __attribute__((aligned(32)));
static OSAlarm ResetAlarm;
static DVDCommandBlock ResetCoverClosedBlock;

static volatile u32 NextCommandBuf;
static volatile BOOL PauseFlag;
static volatile BOOL PausingFlag;
static volatile BOOL FatalErrorFlag;
static volatile BOOL Canceling;
static volatile u32 ResumeFromHere;
static volatile s32 NumInternalRetry;
static BOOL FirstTimeInBootrom;
static volatile BOOL WaitingForCoverOpen;
static volatile BOOL WaitingForCoverClose;
static volatile BOOL MotorStopped;
static volatile BOOL ChangedDisc;
static volatile BOOL PreparingCover;
volatile u32 __DVDLayoutFormat;
static BOOL DVDInitialized;
static volatile u32 BS2Status;
static volatile BOOL Prepared;
static DVDPartitionInfo* TargetPartition;
static DVDPartitionInfo* CurrPartition;
static DVDGameTOC* CurrTOC;
static volatile s64 LastResetEnd;
static u32 MotorState;
static volatile BOOL ResetRequired;
static u32 LastError;
static u32 CancelLastError;
static DVDCallback CancelCallback;
static volatile u32 CurrCommand;
static OSBootInfo* bootInfo;
static void* IDShouldBe;
static DVDCommandBlock* executing;
static void (*LastState)(DVDCommandBlock*);
static BOOL CancelAllSyncFlag;

static BOOL autoInvalidation = TRUE;
static void defaultOptionalCommandChecker(DVDCommandBlock* block, DVDLowCallback cb);
static DVDOptionalCommandChecker checkOptionalCommand = defaultOptionalCommandChecker;
static const u32 OptionalDmaCommands[1] = { 0xFFFFFFFF };
static const u32 OptionalImmCommands[3] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };

void stateReadingFST(void);
void cbForStateReadingFST(u32 intType);
void FatalAlarmHandler(OSAlarm* alarm, OSContext* ctx);
void cbForStateError(u32 intType);
void cbForStoreErrorCode1(s32 result, void* arg);
void cbForStoreErrorCode2(s32 result, void* arg);
u32 CategorizeError(u32 error);
void cbForStoreErrorCode3(s32 result, void* arg);
void cbForStateGettingError(u32 intType);
void cbForUnrecoveredError(u32 intType);
void cbForUnrecoveredErrorRetry(u32 intType);
void cbForStateGoToRetry(u32 intType);
void stateCheckID(void);
void cbForStateReadingTOC(u32 intType);
void cbForStateReadingPartitionInfo(u32 intType);
void cbForStateOpenPartition(u32 intType);
void cbForStateOpenPartition2(u32 intType);
void cbForStateCheckID1(u32 intType);
void cbForStateCheckID2(u32 intType);
void stateCoverClosed(void);
void ResetAlarmHandler(OSAlarm* alarm, OSContext* ctx);
void cbForStateReset(u32 intType);
void stateDownRotation(void);
void cbForStateDownRotation(u32 intType);
void stateCoverClosed_CMD(void);
void cbForStateCoverClosed(u32 intType);
void cbForPrepareCoverRegister(u32 intType);
void CoverAlarmHandler(OSAlarm* alarm, OSContext* ctx);
void stateReady(void);
void stateBusy(DVDCommandBlock* block);
void cbForStateBusy(u32 intType);
BOOL DVDCancelAsync(DVDCommandBlock* block, DVDCallback callback);
void cbForCancelSync(s32 result, DVDCommandBlock* block);
void __BS2DVDLowCallback(u32 type);
void func_80280238(s32 result, DVDCommandBlock* block);

static inline void StampIntType(u32 intType) {
    BOOL enabled = OSDisableInterrupts();
    if (NextCommandBuf == 0) {
        __ErrorInfo.lastCommand[4].intType = intType;
    } else {
        __ErrorInfo.lastCommand[NextCommandBuf - 1].intType = intType;
    }
    OSRestoreInterrupts(enabled);
}

static inline BOOL CheckCancel(u32 resume) {
    DVDCommandBlock* finished;

    if (Canceling) {
        ResumeFromHere = resume;
        Canceling = FALSE;
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (CancelCallback) {
            CancelCallback(0, finished);
        }
        stateReady();
        return TRUE;
    }
    return FALSE;
}

static inline void StartCoverAlarm(void) {
    if (!WaitingForCoverOpen && !WaitingForCoverClose) {
        WaitingForCoverOpen = TRUE;
        OSCreateAlarm(&CoverAlarm);
        OSSetPeriodicAlarm(&CoverAlarm, OSGetTick(), OSMillisecondsToTicks(100), CoverAlarmHandler);
    }
}

void StampCommand(u32 command, u32 offset, u32 length);
void DVDInit(void);
BOOL DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, u32 offset, DVDCallback callback, s32 prio);
BOOL DVDInquiryAsync(DVDCommandBlock* block, void* info, DVDCallback callback);
s32 DVDGetCommandBlockStatus(const DVDCommandBlock* block);
s32 DVDGetDriveStatus(void);
BOOL DVDSetAutoInvalidation(BOOL autoInval);
void DVDResume(void);
s32 DVDCancel(DVDCommandBlock* block);
u32 __DVDGetCoverStatus(void);
void __DVDPrepareResetAsync(DVDCallback callback);
void __DVDPrepareReset(void);
BOOL __DVDTestAlarm(const OSAlarm* alarm);
BOOL __DVDStopMotorAsync(void);
void __DVDRestartMotor(void);

void StampCommand(u32 command, u32 offset, u32 length) {
    BOOL enabled = OSDisableInterrupts();
    if (NextCommandBuf >= 5) {
        NextCommandBuf = 0;
    }
    __ErrorInfo.lastCommand[NextCommandBuf].command = command;
    __ErrorInfo.lastCommand[NextCommandBuf].offset = offset;
    __ErrorInfo.lastCommand[NextCommandBuf].length = length;
    __ErrorInfo.lastCommand[NextCommandBuf].tick = OSGetTick();
    NextCommandBuf++;
    OSRestoreInterrupts(enabled);
}

static void defaultOptionalCommandChecker(DVDCommandBlock* block, DVDLowCallback cb) {
    (void)block;
    (void)cb;
}

void DVDInit(void) {
    if (DVDInitialized) {
        return;
    }

    OSRegisterVersion(__DVDVersion);
    DVDInitialized = TRUE;
    DVDLowInit();
    __DVDFSInit();
    __DVDClearWaitingQueue();
    MotorState = 0;
    bootInfo = (OSBootInfo*)0x80000000;
    IDShouldBe = (void*)0x80000000;
    OSInitThreadQueue(&__DVDThreadQueue);
    DVDLowUnmaskStatusInterrupts();
    DVDLowMaskCoverInterrupt();

    if (bootInfo->magic != 0xE5207C22 && bootInfo->magic != 0x0D15EA5E) {
        FirstTimeInBootrom = TRUE;
    }

    memset(&__ErrorInfo, 0, sizeof(DVDErrorInfo));
    memcpy(__ErrorInfo.gameName, (void*)0x80000000, 4);
    __ErrorInfo.diskNumber = *(u8*)0x80000006;
    __ErrorInfo.gameVersion = *(u8*)0x80000007;
    __DVDLayoutFormat = 0;
    DVDSetAutoFatalMessaging(TRUE);
}

static void stateGettingError(void) {
    StampCommand(0x27, 0, 0);
    DVDLowRequestError(cbForStateGettingError);
}

void stateReadingFST(void) {
    LastState = (void (*)(DVDCommandBlock*))stateReadingFST;
    if (bootInfo->FSTMaxLength < BB2.FSTLength) {
        OSPanic("dvd.c", 1035, "DVDChangeDisk(): FST in the new disc is too big.   ");
    }
    DVDLowClearCoverInterrupt(NULL);
    StampCommand(1, BB2.FSTPosition >> __DVDLayoutFormat,
                 ((BB2.FSTLength << (~__DVDLayoutFormat & 2)) + 31) & ~31);
    DVDLowRead(bootInfo->FSTLocation,
               ((BB2.FSTLength << (~__DVDLayoutFormat & 2)) + 31) & ~31,
               BB2.FSTPosition >> __DVDLayoutFormat,
               cbForStateReadingFST);
}

void cbForStateReadingFST(u32 intType) {
    DVDCommandBlock* finished;

    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }

    if (intType & 1) {
        NumInternalRetry = 0;
        __DVDFSInit();
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = 0;
        if (finished->callback) {
            finished->callback(0, finished);
        }
        stateReady();
    } else {
        stateGettingError();
    }
}

void FatalAlarmHandler(OSAlarm* alarm, OSContext* ctx) {
    (void)alarm;
    (void)ctx;
    __DVDPrintFatalMessage();
}

void cbForStateError(u32 intType) {
    DVDCommandBlock* finished;

    if (__DVDGetAutoFatalMessaging()) {
        OSCreateAlarm(&FatalAlarm);
        OSSetAlarm(&FatalAlarm, 1, FatalAlarmHandler);
        return;
    }

    executing->state = -1;
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }

    FatalErrorFlag = TRUE;
    finished = executing;
    executing = &DummyCommandBlock;
    if (finished->callback) {
        finished->callback(-1, finished);
    }
    if (Canceling) {
        Canceling = FALSE;
        if (CancelCallback) {
            CancelCallback(0, finished);
        }
    }
    stateReady();
}

void cbForStoreErrorCode1(s32 result, void* arg) {
    (void)result;
    (void)arg;
    DVDLowStopMotor(FALSE, FALSE, cbForStateError);
}

void cbForStoreErrorCode2(s32 result, void* arg) {
    (void)result;
    (void)arg;
    DVDLowSetSpinupFlag(0);
    DVDLowReset(cbForStateError);
    ResetRequired = FALSE;
    ResumeFromHere = 0;
}

u32 CategorizeError(u32 error) {
    if (error == 0x00020400) {
        LastError = error;
        return 1;
    }

    error &= 0x00FFFFFF;
    if (error == 0x00062800 || error == 0x00023A00 || error == 0x00053000 || error == 0x000B5A01) {
        return 0;
    }
    if (error == 0x00052000 && (executing->command == 0x25 || LastState == (void (*)(DVDCommandBlock*))stateDownRotation)) {
        return 0;
    }

    NumInternalRetry++;
    if (NumInternalRetry == 2) {
        if (error == LastError) {
            LastError = error;
            return 1;
        } else {
            LastError = error;
            return 2;
        }
    } else {
        LastError = error;
        if (error == 0x00031100 || executing->command == 5) {
            return 2;
        } else {
            return 3;
        }
    }
}

void cbForStoreErrorCode3(s32 result, void* arg) {
    (void)result;
    (void)arg;
    StampCommand(0x10, 0, 0);
    DVDLowStopMotor(FALSE, FALSE, cbForStateGoToRetry);
}

void cbForStateGettingError(u32 intType) {
    u32 error;
    u32 status;
    u32 errorCategory;
    u32 resume;

    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 2) {
        __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
        return;
    }

    error = DVDLowGetImmBufferReg();
    status = error & 0xFF000000;
    errorCategory = CategorizeError(error);

    if (errorCategory == 1) {
        __DVDStoreErrorCode(error, cbForStoreErrorCode1);
        return;
    }

    if (errorCategory == 2 || errorCategory == 3) {
        resume = 0;
    } else {
        if (status == 0x01000000) {
            resume = 4;
        } else if (status == 0x02000000) {
            resume = 6;
        } else if (status == 0x03000000) {
            resume = 3;
        } else if (status == 0x00000000) {
            if (error == 0x00053000) {
                resume = 1;
            } else {
                resume = 5;
            }
        } else {
            resume = 5;
        }
    }

    if (CheckCancel(resume)) {
        return;
    }

    if (errorCategory == 2) {
        __DVDStoreErrorCode(error, cbForStoreErrorCode3);
        return;
    }

    if (errorCategory == 3) {
        if ((error & 0x00FFFFFF) == 0x00031100) {
            StampCommand(2, executing->offset, 0);
            DVDLowSeek(executing->offset, cbForUnrecoveredError);
        } else {
            LastState(executing);
        }
        return;
    }

    if (status == 0x01000000) {
        executing->state = 5;
        MotorState = 1;
        StartCoverAlarm();
        return;
    } else if (status == 0x02000000) {
        executing->state = 3;
        stateCoverClosed();
        return;
    } else if (status == 0x03000000) {
        executing->state = 4;
        MotorState = 1;
        StartCoverAlarm();
        return;
    } else if (status == 0x00000000) {
        if (error == 0x00053000) {
            StampCommand(0x10, 0, 0);
            DVDLowStopMotor(FALSE, FALSE, cbForStateCheckID1);
        } else {
            __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
        }
        return;
    } else {
        __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
    }
}

void cbForUnrecoveredError(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        StampCommand(0x10, 0, 0);
        DVDLowStopMotor(FALSE, FALSE, cbForStateGoToRetry);
    } else {
        StampCommand(0x27, 0, 0);
        DVDLowRequestError(cbForUnrecoveredErrorRetry);
    }
}

void cbForUnrecoveredErrorRetry(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 2) {
        __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
        return;
    }
    __DVDStoreErrorCode(DVDLowGetImmBufferReg(), cbForStoreErrorCode1);
}

void cbForStateGoToRetry(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 2) {
        __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
        return;
    }

    NumInternalRetry = 0;
    if (CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 13 ||
        CurrCommand == 33 || CurrCommand == 34 || CurrCommand == 15 || CurrCommand == 37) {
        ResetRequired = TRUE;
    }

    if (CheckCancel(2)) {
        return;
    }

    executing->state = 11;
    MotorState = 1;
    StartCoverAlarm();
}

void stateCheckID(void) {
    switch (CurrCommand) {
    case 3:
        ChangedDisc = FALSE;
        if (DVDCompareDiskID(IDBuffer, executing->id)) {
            memcpy(IDShouldBe, IDBuffer, 0x20);
            executing->state = 1;
            DCInvalidateRange(&BB2, 0x20);
            NumInternalRetry = 0;
            DVDLowClearCoverInterrupt(NULL);
            StampCommand(0x21, 0x10000, 0x20);
            DVDLowUnencryptedRead(&TocBuffer, 0x20, 0x10000, cbForStateReadingTOC);
        } else {
            StampCommand(0x10, 0, 0);
            DVDLowStopMotor(FALSE, FALSE, cbForStateCheckID1);
        }
        break;
    default:
        if (memcmp(IDBuffer, IDShouldBe, 0x20) != 0) {
            StampCommand(0x10, 0, 0);
            DVDLowStopMotor(FALSE, FALSE, cbForStateCheckID1);
        } else {
            NumInternalRetry = 0;
            DVDLowClearCoverInterrupt(NULL);
            StampCommand(0x21, 0x10000, 0x20);
            DVDLowUnencryptedRead(&TocBuffer, 0x20, 0x10000, cbForStateReadingTOC);
        }
        break;
    }
}

void cbForStateReadingTOC(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        CurrTOC = &TocBuffer;
        DVDLowClearCoverInterrupt(NULL);
        StampCommand(0x21, 0x10008, 0x20);
        DVDLowUnencryptedRead(PartitionInfo, 0x20, 0x10008, cbForStateReadingPartitionInfo);
    } else {
        stateGettingError();
    }
}

void cbForStateReadingPartitionInfo(u32 intType) {
    s16 i;

    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        CurrPartition = PartitionInfo;
        TargetPartition = NULL;
        for (i = 0; (u32)i < CurrTOC->numGamePartitions; i++) {
            if (CurrPartition->type == 0) {
                TargetPartition = CurrPartition;
            }
            CurrPartition++;
        }

        if (TargetPartition != NULL) {
            switch (CurrCommand) {
            case 3:
                NumInternalRetry = 0;
                DVDLowClearCoverInterrupt(NULL);
                StampCommand(0x22, TargetPartition->offset, 0);
                DVDLowOpenPartition(TargetPartition->offset, NULL, 0, NULL, TmdBuffer, cbForStateOpenPartition);
                break;
            default:
                NumInternalRetry = 0;
                DVDLowClearCoverInterrupt(NULL);
                StampCommand(0x22, TargetPartition->offset, 0);
                DVDLowOpenPartition(TargetPartition->offset, NULL, 0, NULL, TmdBuffer, cbForStateOpenPartition2);
                break;
            }
        } else {
            if (CheckCancel(1)) {
                return;
            }
            executing->state = 6;
            MotorState = 1;
            StartCoverAlarm();
        }
    } else {
        stateGettingError();
    }
}

void cbForStateOpenPartition(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        DVDLowClearCoverInterrupt(NULL);
        StampCommand(1, 0x108, 0x20);
        DVDLowRead(&BB2, 0x20, 0x108, cbForStateCheckID2);
    } else {
        stateGettingError();
    }
}

void cbForStateOpenPartition2(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        if (CheckCancel(0)) {
            return;
        }
        executing->state = 1;
        stateBusy(executing);
    } else {
        stateGettingError();
    }
}

void cbForStateCheckID1(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 2) {
        __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
        return;
    }
    NumInternalRetry = 0;
    if (CheckCancel(1)) {
        return;
    }
    executing->state = 6;
    MotorState = 1;
    StartCoverAlarm();
}

void cbForStateCheckID2(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        stateReadingFST();
    } else {
        stateGettingError();
    }
}

void stateCoverClosed(void) {
    DVDCommandBlock* finished;

    MotorState = 1;
    switch (CurrCommand) {
        case 5:
        case 4:
        case 13:
        case 15:
        case 33:
        case 34:
        case 37:
            __DVDClearWaitingQueue();
            finished = executing;
            executing = &DummyCommandBlock;
            if (finished->callback) {
                finished->callback(-4, finished);
            }
            stateReady();
            break;
        case 32:
            MotorState = 0;
            /* fallthrough */
        case 35:
        case 36:
        case 38:
            executing->state = 1;
            stateBusy(executing);
            break;
        case 1:
        case 2:
            if (__OSInIPL) {
                break;
            }
            /* fallthrough */
        default:
            MotorState = 0;
            DVDLowSetSpinupFlag(1);
            DVDLowReset(cbForStateReset);
            break;
    }
}

void ResetAlarmHandler(OSAlarm* alarm, OSContext* ctx) {
    (void)alarm;
    (void)ctx;
    if (*(u16*)0x800030E6 == 0x8003) {
        LastState = (void (*)(DVDCommandBlock*))stateDownRotation;
        stateDownRotation();
    } else {
        DCInvalidateRange(IDBuffer, 0x20);
        LastState = (void (*)(DVDCommandBlock*))stateCoverClosed_CMD;
        stateCoverClosed_CMD();
    }
}

void cbForStateReset(u32 intType) {
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        LastResetEnd = __OSGetSystemTime();
        ResetRequired = FALSE;
        ResumeFromHere = 0;
        OSCreateAlarm(&ResetAlarm);
        OSSetAlarm(&ResetAlarm, OSMillisecondsToTicks(100), ResetAlarmHandler);
    } else {
        stateGettingError();
    }
}

void stateDownRotation(void) {
    DVDLowClearCoverInterrupt(NULL);
    StampCommand(0x25, 0, 0);
    DVDLowSetMaxRotation(0x20000, cbForStateDownRotation);
}

void cbForStateDownRotation(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        DCInvalidateRange(IDBuffer, 0x20);
        LastState = (void (*)(DVDCommandBlock*))stateCoverClosed_CMD;
        stateCoverClosed_CMD();
    } else {
        stateGettingError();
    }
}

void stateCoverClosed_CMD(void) {
    DVDLowClearCoverInterrupt(NULL);
    StampCommand(5, 0, 0x20);
    DVDLowReadDiskId(IDBuffer, cbForStateCoverClosed);
}

void cbForStateCoverClosed(u32 intType) {
    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }
    if (intType & 1) {
        NumInternalRetry = 0;
        stateCheckID();
    } else {
        stateGettingError();
    }
}

void cbForPrepareCoverRegister(u32 intType) {
    (void)intType;
    PreparingCover = FALSE;
    if (WaitingForCoverClose) {
        if (!(DVDLowGetCoverRegister() & 1)) {
            OSCancelAlarm(&CoverAlarm);
            WaitingForCoverClose = FALSE;
            WaitingForCoverClose = FALSE;
            if (CurrCommand == 3) {
                ChangedDisc = TRUE;
            }
            if (MotorState == 2) {
                if (executing) {
                    executing->state = 12;
                }
                return;
            }
            DVDLowMaskCoverInterrupt();
            if (executing) {
                executing->state = 3;
                stateCoverClosed();
            } else {
                ResumeFromHere = 7;
            }
        }
    } else {
        if (DVDLowGetCoverRegister() & 1) {
            WaitingForCoverOpen = FALSE;
            WaitingForCoverClose = TRUE;
            if (MotorState == 2) {
                executing->state = 12;
            } else {
                executing->state = 5;
            }
        } else if (DVDLowGetCoverRegister() & 4) {
            OSCancelAlarm(&CoverAlarm);
            WaitingForCoverOpen = FALSE;
            DVDLowClearCoverInterrupt(NULL);
            WaitingForCoverClose = FALSE;
            if (CurrCommand == 3) {
                ChangedDisc = TRUE;
            }
            if (MotorState == 2) {
                if (executing) {
                    executing->state = 12;
                }
                return;
            }
            DVDLowMaskCoverInterrupt();
            if (executing) {
                executing->state = 3;
                stateCoverClosed();
            } else {
                ResumeFromHere = 7;
            }
        }
    }
}

void CoverAlarmHandler(OSAlarm* alarm, OSContext* ctx) {
    (void)alarm;
    (void)ctx;
    if (!PreparingCover) {
        PreparingCover = TRUE;
        DVDLowPrepareCoverRegister(cbForPrepareCoverRegister);
    }
}

void stateReady(void) {
    DVDCommandBlock* finished;

    if (!__DVDCheckWaitingQueue()) {
        executing = NULL;
        return;
    }
    if (PauseFlag) {
        PausingFlag = TRUE;
        executing = NULL;
        return;
    }

    executing = __DVDPopWaitingQueue();
    if (FatalErrorFlag) {
        executing->state = -1;
        finished = executing;
        executing = &DummyCommandBlock;
        if (finished->callback) {
            finished->callback(-1, finished);
        }
        stateReady();
        return;
    }

    CurrCommand = executing->command;
    if (CurrCommand == 0x20 || CurrCommand == 0x0E || CurrCommand == 0x23) {
        ResumeFromHere = 0;
    }

    if (ResumeFromHere) {
        switch (ResumeFromHere) {
            case 2:
                executing->state = 11;
                MotorState = 1;
                StartCoverAlarm();
                break;
            case 3:
                executing->state = 4;
                MotorState = 1;
                StartCoverAlarm();
                break;
            case 4:
                executing->state = 5;
                MotorState = 1;
                StartCoverAlarm();
                break;
            case 1:
            case 6:
            case 7:
                executing->state = 3;
                stateCoverClosed();
                break;
            case 5:
                __DVDStoreErrorCode(CancelLastError, cbForStoreErrorCode1);
                break;
        }
        ResumeFromHere = 0;
    } else {
        switch (MotorState) {
            case 2:
                if (MotorStopped) {
                    executing->state = 12;
                } else {
                    executing->state = 3;
                    stateCoverClosed();
                }
                break;
            case 0:
                executing->state = 1;
                stateBusy(executing);
                break;
            case 1:
            default:
                stateCoverClosed();
                break;
        }
    }
}

void stateBusy(DVDCommandBlock* block) {
    DVDCommandBlock* finished;

    LastState = stateBusy;
    switch (block->command) {
        case 5:
        case 2:
        case 3:
        case 15:
        case 14:
        case 13:
        case 16:
        case 34:
        case 37:
            StampCommand(block->command, block->offset, block->length);
            break;
        default:
            break;
    }

    switch (block->command) {
        case 5:
            DVDLowClearCoverInterrupt(NULL);
            block->currTransferSize = 0x20;
            DVDLowReadDiskId(block->addr, cbForStateBusy);
            break;
        case 1:
        case 4:
            if (block->length == 0) {
                finished = executing;
                executing = &DummyCommandBlock;
                finished->state = 0;
                if (finished->callback) {
                    finished->callback(0, finished);
                }
                stateReady();
            } else {
                DVDLowClearCoverInterrupt(NULL);
                block->currTransferSize = (block->length - block->transferredSize > 0x80000) ? 0x80000 : (block->length - block->transferredSize);
                StampCommand(block->command, block->offset + (block->transferredSize >> 2), block->currTransferSize);
                DVDLowRead((u8*)block->addr + block->transferredSize,
                           block->currTransferSize,
                           block->offset + (block->transferredSize >> 2),
                           cbForStateBusy);
            }
            break;
        case 2:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowSeek(block->offset, cbForStateBusy);
            break;
        case 3:
            DVDLowStopMotor(FALSE, FALSE, cbForStateBusy);
            break;
        case 15:
            DVDLowStopMotor(FALSE, FALSE, cbForStateBusy);
            break;
        case 13:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowAudioBufferConfig((BOOL)block->offset, block->length, cbForStateBusy);
            break;
        case 14:
            DVDLowClearCoverInterrupt(NULL);
            block->currTransferSize = 0x20;
            DVDLowInquiry(block->addr, cbForStateBusy);
            break;
        case 16:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowStopMotor(FALSE, FALSE, cbForStateBusy);
            break;
        case 32:
            DVDLowSetSpinupFlag(1);
            DVDLowReset(cbForStateBusy);
            break;
        case 33:
            if (block->length == 0) {
                finished = executing;
                executing = &DummyCommandBlock;
                finished->state = 0;
                if (finished->callback) {
                    finished->callback(0, finished);
                }
                stateReady();
            } else {
                DVDLowClearCoverInterrupt(NULL);
                block->currTransferSize = (block->length - block->transferredSize > 0x80000) ? 0x80000 : (block->length - block->transferredSize);
                StampCommand(block->command, block->offset + (block->transferredSize >> 2), block->currTransferSize);
                DVDLowUnencryptedRead((u8*)block->addr + block->transferredSize,
                                      block->currTransferSize,
                                      block->offset + (block->transferredSize >> 2),
                                      cbForStateBusy);
            }
            break;
        case 34:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowOpenPartition(block->offset, NULL, 0, NULL, block->addr, cbForStateBusy);
            break;
        case 35:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowClosePartition(cbForStateBusy);
            break;
        case 36:
            DVDLowPrepareCoverRegister(cbForStateBusy);
            break;
        case 38:
            DVDLowPrepareCoverRegister(cbForStateBusy);
            break;
        case 37:
            DVDLowClearCoverInterrupt(NULL);
            DVDLowSetMaxRotation(0x20000, cbForStateBusy);
            break;
        default:
            checkOptionalCommand(block, cbForStateBusy);
            break;
    }
}

static inline BOOL IsDmaCommand(u32 command) {
    u32 i;
    if (command == 1 || command == 4 || command == 5 || command == 33 || command == 14) {
        return TRUE;
    }
    for (i = 0; i < 1; i++) {
        if (command == OptionalDmaCommands[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL IsImmCommandWithResult(u32 command) {
    u32 i;
    if (command == 9 || command == 10 || command == 11 || command == 12) {
        return TRUE;
    }
    for (i = 0; i < 3; i++) {
        if (command == OptionalImmCommands[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void cbForStateBusy(u32 intType) {
    DVDCommandBlock* finished;

    StampIntType(intType);
    if (intType == 0x10) {
        __DVDStoreErrorCode(0x01234568, cbForStoreErrorCode2);
        return;
    }
    if (intType == 0x20) {
        __DVDStoreErrorCode(0x01234569, cbForStoreErrorCode2);
        return;
    }

    if (CurrCommand == 3 || CurrCommand == 15) {
        if (intType & 2) {
            __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
            return;
        }
        NumInternalRetry = 0;
        if (CurrCommand == 15) {
            ResetRequired = TRUE;
        }
        if (CheckCancel(7)) {
            return;
        }
        if (MotorState != 2) {
            executing->state = 7;
            MotorState = 1;
            StartCoverAlarm();
        }
        return;
    }

    if (IsDmaCommand(CurrCommand)) {
        executing->transferredSize += (intType & 9) ? executing->currTransferSize : 0;
    }

    if (CancelAllSyncFlag) {
        CancelAllSyncFlag = FALSE;
        Canceling = FALSE;
        finished = executing;
        executing = &DummyCommandBlock;
        finished->state = 10;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (CancelCallback) {
            CancelCallback(0, finished);
        }
        stateReady();
        return;
    }

    if (intType & 1) {
        NumInternalRetry = 0;
        if (CurrCommand == 16) {
            finished = executing;
            MotorState = (finished->offset != 0) ? 2U : 1U;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
            return;
        }
        if (CurrCommand == 32) {
            LastResetEnd = __OSGetSystemTime();
            ResetRequired = FALSE;
            ResumeFromHere = 0;
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
            return;
        }
        if (CheckCancel(0)) {
            return;
        }
        if (CurrCommand == 38) {
            u32 reg = DVDLowGetCoverRegister();
            s32 ret;
            if ((__OSGetSystemTime() - LastResetEnd) < OSMillisecondsToTicks(100)) {
                ret = 0;
            } else if (reg & 1) {
                ret = 1;
            } else {
                ret = 2;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            finished->offset = (u32)ret;
            if (finished->callback) {
                finished->callback(ret, finished);
            }
            stateReady();
            return;
        }
        if (CurrCommand == 36) {
            u32 reg = DVDLowGetCoverRegister();
            s32 ret;
            if (((reg >> 2) & 1) || (reg & 1)) {
                ret = 0;
            } else {
                ret = (ResumeFromHere == 0) ? 1 : 0;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            finished->offset = (u32)ret;
            if (finished->callback) {
                finished->callback(ret, finished);
            }
            stateReady();
            return;
        }
        if (IsDmaCommand(CurrCommand)) {
            if (executing->transferredSize != executing->length) {
                stateBusy(executing);
                return;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback((s32)finished->transferredSize, finished);
            }
            stateReady();
        } else if (IsImmCommandWithResult(CurrCommand)) {
            s32 result;
            if (CurrCommand == 11 || CurrCommand == 10) {
                result = (s32)(DVDLowGetImmBufferReg() << 2);
            } else {
                result = (s32)DVDLowGetImmBufferReg();
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(result, finished);
            }
            stateReady();
        } else {
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
        }
    } else {
        if (CurrCommand == 14) {
            __DVDStoreErrorCode(0x01234567, cbForStoreErrorCode1);
            return;
        }
        if ((CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 33 || CurrCommand == 14) &&
            executing->transferredSize == executing->length) {
            if (CheckCancel(0)) {
                return;
            }
            finished = executing;
            executing = &DummyCommandBlock;
            finished->state = 0;
            if (finished->callback) {
                finished->callback((s32)finished->transferredSize, finished);
            }
            stateReady();
            return;
        }
        stateGettingError();
    }
}

static inline BOOL issueCommand(s32 prio, DVDCommandBlock* block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation &&
        (block->command == 1 || block->command == 4 || block->command == 5 ||
         block->command == 33 || block->command == 14)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(prio, block);
    if (executing == NULL && PauseFlag == FALSE) {
        stateReady();
    }
    OSRestoreInterrupts(level);
    return result;
}

BOOL DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, u32 offset, DVDCallback callback, s32 prio) {
    block->command = 1;
    block->addr = addr;
    block->length = (u32)length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;
    return issueCommand(prio, block);
}

BOOL DVDInquiryAsync(DVDCommandBlock* block, void* info, DVDCallback callback) {
    block->command = 14;
    block->addr = info;
    block->length = 0x20;
    block->transferredSize = 0;
    block->callback = callback;
    return issueCommand(2, block);
}

s32 DVDGetCommandBlockStatus(const DVDCommandBlock* block) {
    BOOL enabled;
    s32 retVal;
    DVDCommandBlock* next;

    enabled = OSDisableInterrupts();
    if (block->state == 3) {
        retVal = 1;
    } else if (block->state == 5) {
        retVal = 4;
    } else if (executing == &ResetCoverClosedBlock) {
        next = __DVDGetNextWaitingQueue();
        if (next) {
            if (block == next) {
                retVal = 1;
            } else {
                retVal = block->state;
            }
        } else {
            if (block == &ResetCoverClosedBlock) {
                retVal = 0;
            } else {
                retVal = block->state;
            }
        }
    } else {
        retVal = block->state;
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 DVDGetDriveStatus(void) {
    BOOL enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    if (FatalErrorFlag) {
        retVal = -1;
    } else if (PausingFlag) {
        retVal = 8;
    } else if (executing == NULL) {
        retVal = 0;
    } else if (executing == &DummyCommandBlock) {
        retVal = 0;
    } else {
        retVal = DVDGetCommandBlockStatus(executing);
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

BOOL DVDSetAutoInvalidation(BOOL autoInval) {
    BOOL prev = autoInvalidation;
    autoInvalidation = autoInval;
    return prev;
}

void DVDResume(void) {
    BOOL level = OSDisableInterrupts();
    PauseFlag = FALSE;
    if (PausingFlag) {
        PausingFlag = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(level);
}

BOOL DVDCancelAsync(DVDCommandBlock* block, DVDCallback callback) {
    BOOL enabled = OSDisableInterrupts();

    switch (block->state) {
        case -1:
        case 0:
        case 10:
            if (callback) {
                callback(0, block);
            }
            break;
        case 1:
            if (Canceling) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            Canceling = TRUE;
            CancelCallback = callback;
            if (block->command == 4 || block->command == 33 || block->command == 34 || block->command == 1) {
                CancelAllSyncFlag = TRUE;
            }
            break;
        case 2:
            __DVDDequeueWaitingQueue(block);
            block->state = 10;
            if (block->callback) {
                block->callback(-3, block);
            }
            if (callback) {
                callback(0, block);
            }
            break;
        case 3:
            switch (block->command) {
                case 5:
                case 4:
                case 13:
                case 15:
                case 33:
                case 34:
                case 37:
                    if (callback) {
                        callback(0, block);
                    }
                    break;
                case 1:
                case 2:
                    if (__OSInIPL) {
                        executing = &DummyCommandBlock;
                        block->state = 10;
                        if (block->callback) {
                            block->callback(-3, block);
                        }
                        if (callback) {
                            callback(0, block);
                        }
                        stateReady();
                        break;
                    }
                    /* fallthrough */
                default:
                    if (Canceling) {
                        OSRestoreInterrupts(enabled);
                        return FALSE;
                    }
                    Canceling = TRUE;
                    CancelCallback = callback;
                    break;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 11:
            if (!WaitingForCoverClose && !WaitingForCoverOpen) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            if (WaitingForCoverOpen) {
                OSCancelAlarm(&CoverAlarm);
                WaitingForCoverOpen = FALSE;
            }
            if (block->state == 4) {
                ResumeFromHere = 3;
            }
            if (block->state == 5) {
                ResumeFromHere = 4;
            }
            if (block->state == 6) {
                ResumeFromHere = 1;
            }
            if (block->state == 11) {
                ResumeFromHere = 2;
            }
            if (block->state == 7) {
                ResumeFromHere = 7;
            }
            executing = &DummyCommandBlock;
            block->state = 10;
            if (block->callback) {
                block->callback(-3, block);
            }
            if (callback) {
                callback(0, block);
            }
            stateReady();
            break;
        case 12:
            executing = &DummyCommandBlock;
            block->state = 10;
            if (block->callback) {
                block->callback(-3, block);
            }
            if (callback) {
                callback(0, block);
            }
            stateReady();
            break;
        default:
            break;
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

s32 DVDCancel(DVDCommandBlock* block) {
    BOOL result;
    s32 state;
    u32 command;
    BOOL enabled;

    result = DVDCancelAsync(block, cbForCancelSync);
    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();
    for (;;) {
        state = block->state;
        if (state == 0 || state == -1 || state == 10) {
            break;
        }
        if (state == 3) {
            command = block->command;
            if (command == 4 || command == 5 || command == 13 ||
                command == 33 || command == 34 || command == 15 || command == 37) {
                break;
            }
        }
        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

void cbForCancelSync(s32 result, DVDCommandBlock* block) {
    (void)result;
    (void)block;
    OSWakeupThread(&__DVDThreadQueue);
}

void __BS2DVDLowCallback(u32 type) {
    BS2Status = type;
}

u32 __DVDGetCoverStatus(void) {
    u32 reg;

    BS2Status = 0;
    DVDLowPrepareCoverRegister(__BS2DVDLowCallback);
    while (BS2Status == 0) {
    }
    if (!(BS2Status & 1)) {
        return 0;
    }
    reg = DVDLowGetCoverRegister();
    if ((__OSGetSystemTime() - LastResetEnd) < OSMillisecondsToTicks(100)) {
        return 0;
    }
    if (reg & 1) {
        return 1;
    }
    return 2;
}

static inline void DVDPause(void) {
    BOOL level = OSDisableInterrupts();
    PauseFlag = TRUE;
    if (executing == NULL) {
        PausingFlag = TRUE;
    }
    OSRestoreInterrupts(level);
}

static inline void DVDCancelAllAsync(DVDCallback callback) {
    BOOL enabled;
    DVDCommandBlock* p;

    enabled = OSDisableInterrupts();
    DVDPause();
    while ((p = __DVDPopWaitingQueue()) != NULL) {
        DVDCancelAsync(p, NULL);
    }
    if (executing) {
        DVDCancelAsync(executing, callback);
    } else if (callback) {
        callback(0, NULL);
    }
    DVDResume();
    OSRestoreInterrupts(enabled);
}

void __DVDPrepareResetAsync(DVDCallback callback) {
    BOOL enabled = OSDisableInterrupts();

    __DVDClearWaitingQueue();
    if (Canceling) {
        CancelCallback = callback;
    } else {
        if (executing) {
            executing->callback = NULL;
        }
        DVDCancelAllAsync(callback);
    }
    OSRestoreInterrupts(enabled);
}

void func_80280238(s32 result, DVDCommandBlock* block) {
    (void)result;
    (void)block;
    Prepared = TRUE;
}

void __DVDPrepareReset(void) {
    OSDisableInterrupts();
    Prepared = FALSE;
    __DVDPrepareResetAsync(func_80280238);
    OSEnableInterrupts();
    while (Prepared != TRUE) {
    }
}

BOOL __DVDTestAlarm(const OSAlarm* alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}

BOOL __DVDStopMotorAsync(void) {
    return TRUE;
}

void __DVDRestartMotor(void) {
}
