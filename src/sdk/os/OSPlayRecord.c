#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct OSAlarm {
    u8 raw[0x30];
} OSAlarm;

typedef struct NANDFileInfo {
    u8 raw[0x8C];
} NANDFileInfo;

typedef struct NANDCommandBlock {
    u8 raw[0xB8];
} NANDCommandBlock;

typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

typedef struct OSPlayRecord {
    u32 checkSum;
    u16 titleName[42];
    s64 playStartTime;
    s64 playTime;
    char titleId[4];
    char makerId[2];
    u8 padding[18];
} OSPlayRecord;

extern s32 NANDInit(void);
extern s32 NANDOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDReadAsync(NANDFileInfo *info, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDWriteAsync(NANDFileInfo *info, const void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDSeekAsync(NANDFileInfo *info, s32 offset, s32 whence, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDWrite(NANDFileInfo *info, const void *buf, u32 length);
extern s32 NANDClose(NANDFileInfo *info);
extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler);
extern void OSCancelAlarm(OSAlarm *alarm);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern s64 OSGetTime(void);

u32 __OSBusClock : 0x800000F8;
#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OSSecondsToTicks(sec) ((sec) * (s64)OS_TIMER_CLOCK)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))

#define PLAYRECORD_STATE_STARTED    0
#define PLAYRECORD_STATE_OPEN       1
#define PLAYRECORD_STATE_READ       2
#define PLAYRECORD_STATE_SEEK       3
#define PLAYRECORD_STATE_SET_ALARM  4
#define PLAYRECORD_STATE_WRITE      5
#define PLAYRECORD_STATE_CLOSE      6
#define PLAYRECORD_STATE_CLOSED     7
#define PLAYRECORD_STATE_TIMEOUT    8
#define PLAYRECORD_STATE_STOPPED    9

static OSPlayRecord PlayRecord __attribute__((aligned(32)));
static OSAlarm PlayRecordAlarm;
static NANDFileInfo FileInfo;
static NANDCommandBlock Block;

static s32 PlayRecordState = PLAYRECORD_STATE_STOPPED;
static BOOL PlayRecordGet;
static BOOL PlayRecordError;
static BOOL PlayRecordTerminate;
static volatile BOOL PlayRecordTerminated;
static BOOL PlayRecordRetry;
static s32 PlayRecordLastError;
static s64 PlayRecordLastTime;

static void PlayRecordCallback(s32 result, NANDCommandBlock *block);
void PlayRecordAlarmCallback(OSAlarm *alarm, void *context);
void __OSStartPlayRecord(void);
void __OSStopPlayRecord(void);

BOOL __OSReadPlayRecord(void);
BOOL __OSReadPlayRecord(void) {
    (void)&PlayRecord;
    (void)&PlayRecordAlarm;
    (void)&FileInfo;
    (void)&Block;
    return FALSE;
}

static u32 PlayRecordCalcCheckSum(void) {
    u32 *ptr = (u32 *)&PlayRecord.titleName[0];
    u32 sum = 0;
    int i;

    for (i = 0; i < 31; i++) {
        sum += *ptr++;
    }
    return sum;
}

void PlayRecordAlarmCallback(OSAlarm *alarm, void *context) {
    (void)alarm;
    (void)context;
    PlayRecordCallback(0, NULL);
}

static void PlayRecordCallback(s32 result, NANDCommandBlock *block) {
    s32 ret = 0;
    (void)block;

    PlayRecordLastError = result;
    if (PlayRecordTerminate) {
        PlayRecordTerminated = TRUE;
        return;
    }

    if (!PlayRecordRetry) {
        switch (PlayRecordState) {
            case PLAYRECORD_STATE_STARTED:
                PlayRecordState = PLAYRECORD_STATE_OPEN;
                break;

            case PLAYRECORD_STATE_OPEN:
                if (result == -10) {
                    PlayRecordRetry = TRUE;
                    OSCreateAlarm(&PlayRecordAlarm);
                    OSSetAlarm(&PlayRecordAlarm, OSSecondsToTicks(1), PlayRecordAlarmCallback);
                    return;
                } else if (result == 0) {
                    if (!PlayRecordGet) {
                        PlayRecordState = PLAYRECORD_STATE_READ;
                    } else {
                        PlayRecordState = PLAYRECORD_STATE_SET_ALARM;
                    }
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = PLAYRECORD_STATE_CLOSED;
                    return;
                }
                break;

            case PLAYRECORD_STATE_READ:
                if (result == sizeof(OSPlayRecord)) {
                    PlayRecordGet = TRUE;
                    PlayRecordLastTime = PlayRecord.playTime;
                    PlayRecordState = PLAYRECORD_STATE_SEEK;
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = PLAYRECORD_STATE_CLOSE;
                }
                break;

            case PLAYRECORD_STATE_SEEK:
                if (result == 0) {
                    PlayRecordState = PLAYRECORD_STATE_SET_ALARM;
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = PLAYRECORD_STATE_CLOSE;
                }
                break;

            case PLAYRECORD_STATE_SET_ALARM:
                PlayRecordState = PLAYRECORD_STATE_WRITE;
                break;

            case PLAYRECORD_STATE_WRITE:
                if (result == sizeof(OSPlayRecord)) {
                    if (OSGetTime() - PlayRecordLastTime > OSSecondsToTicks(300)) {
                        PlayRecordState = PLAYRECORD_STATE_CLOSE;
                    } else {
                        PlayRecordState = PLAYRECORD_STATE_SEEK;
                    }
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = PLAYRECORD_STATE_CLOSE;
                }
                break;

            case PLAYRECORD_STATE_CLOSE:
                if (PlayRecordError) {
                    PlayRecordState = PLAYRECORD_STATE_CLOSED;
                    return;
                } else if (result == 0) {
                    PlayRecordLastTime = PlayRecord.playTime;
                    PlayRecordState = PLAYRECORD_STATE_OPEN;
                } else {
                    PlayRecordState = PLAYRECORD_STATE_CLOSED;
                    PlayRecordError = TRUE;
                    return;
                }
                break;

            default:
                PlayRecordState = PLAYRECORD_STATE_CLOSED;
                PlayRecordError = TRUE;
                return;
        }
    }

    PlayRecordRetry = FALSE;

    switch (PlayRecordState) {
        case PLAYRECORD_STATE_OPEN:
            ret = NANDOpenAsync("/title/00000001/00000002/data/play_rec.dat", &FileInfo, 3,
                                PlayRecordCallback, &Block);
            break;

        case PLAYRECORD_STATE_READ:
            ret = NANDReadAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord),
                                PlayRecordCallback, &Block);
            break;

        case PLAYRECORD_STATE_SEEK:
            ret = NANDSeekAsync(&FileInfo, 0, 0, PlayRecordCallback, &Block);
            break;

        case PLAYRECORD_STATE_SET_ALARM:
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, OSSecondsToTicks(60), PlayRecordAlarmCallback);
            break;

        case PLAYRECORD_STATE_WRITE:
            PlayRecord.playTime = OSGetTime();
            PlayRecord.checkSum = PlayRecordCalcCheckSum();
            ret = NANDWriteAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord),
                                 PlayRecordCallback, &Block);
            break;

        case PLAYRECORD_STATE_CLOSE:
            ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);
            break;
    }

    if (ret != 0) {
        if (ret == -3) {
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, OSSecondsToTicks(1), PlayRecordAlarmCallback);
            PlayRecordRetry = TRUE;
        } else {
            PlayRecordError = TRUE;
            switch (PlayRecordState) {
                case PLAYRECORD_STATE_READ:
                case PLAYRECORD_STATE_SEEK:
                case PLAYRECORD_STATE_WRITE:
                    PlayRecordState = PLAYRECORD_STATE_CLOSE;
                    ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);
                    if (ret == -3) {
                        PlayRecordRetry = TRUE;
                        OSCreateAlarm(&PlayRecordAlarm);
                        OSSetAlarm(&PlayRecordAlarm, OSSecondsToTicks(1), PlayRecordAlarmCallback);
                    }
                    break;

                default:
                    PlayRecordState = PLAYRECORD_STATE_CLOSED;
                    break;
            }
        }
    }

    PlayRecordLastError = ret;
}

void __OSStartPlayRecord(void) {
    if (NANDInit() == 0) {
        PlayRecordTerminate = FALSE;
        PlayRecordGet = FALSE;
        PlayRecordState = PLAYRECORD_STATE_STARTED;
        PlayRecordError = FALSE;
        PlayRecordRetry = FALSE;
        PlayRecordTerminated = FALSE;
        PlayRecordLastError = 0;
        PlayRecordCallback(0, NULL);
    }
}

void __OSStopPlayRecord(void) {
    BOOL enabled;
    s64 start;

    enabled = OSDisableInterrupts();
    PlayRecordTerminate = TRUE;
    if (PlayRecordState == PLAYRECORD_STATE_CLOSED ||
        PlayRecordState == PLAYRECORD_STATE_STARTED ||
        PlayRecordState == PLAYRECORD_STATE_STOPPED ||
        PlayRecordState == PLAYRECORD_STATE_TIMEOUT) {
        OSRestoreInterrupts(enabled);
        goto end;
    } else if (PlayRecordState == PLAYRECORD_STATE_SET_ALARM) {
        OSCancelAlarm(&PlayRecordAlarm);
        OSRestoreInterrupts(enabled);
        PlayRecord.playTime = OSGetTime();
        PlayRecord.checkSum = PlayRecordCalcCheckSum();
        NANDWrite(&FileInfo, &PlayRecord, sizeof(OSPlayRecord));
        NANDClose(&FileInfo);
        goto end;
    } else if (PlayRecordRetry) {
        OSCancelAlarm(&PlayRecordAlarm);
        OSRestoreInterrupts(enabled);
    } else {
        OSRestoreInterrupts(enabled);
        start = OSGetTime();
        while (TRUE) {
            if (PlayRecordTerminated) {
                break;
            }
            if (OSGetTime() - start > OSMillisecondsToTicks(500)) {
                PlayRecordState = PLAYRECORD_STATE_TIMEOUT;
                return;
            }
        }
    }

    switch (PlayRecordState) {
        case PLAYRECORD_STATE_READ:
        case PLAYRECORD_STATE_SEEK:
        case PLAYRECORD_STATE_WRITE:
            NANDClose(&FileInfo);
            break;

        case PLAYRECORD_STATE_OPEN:
            if (PlayRecordLastError == 0 && !PlayRecordRetry) {
                NANDClose(&FileInfo);
            }
            break;

        case PLAYRECORD_STATE_CLOSE:
            if (PlayRecordRetry) {
                NANDClose(&FileInfo);
            }
            break;
    }

end:
    PlayRecordState = PLAYRECORD_STATE_STOPPED;
}
