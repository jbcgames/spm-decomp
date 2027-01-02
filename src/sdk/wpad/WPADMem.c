#pragma warn_unusedvar off
#pragma warn_unusedarg off
#pragma warn_implicitconv off
#define VERSION_RSPE01_01 1
#include <common.h>

extern void *memcpy(void *dst, const void *src, u32 n);
extern void DEBUGPrint(const char *fmt, ...);

#define WPAD_MAX_CONTROLLERS 4
#define RX_BUFFER_SIZE 96
#define RPT_MAX_SIZE 21

#define WPAD_ERR_OK 0
#define WPAD_ERR_NO_CONTROLLER -1
#define WPAD_ERR_BUSY -2
#define WPAD_ERR_TRANSFER -3
#define WPAD_ERR_INVALID -4
#define WPAD_ERR_CORRUPTED -7

#define WPAD_DEV_CORE 0
#define WPAD_DEV_FREESTYLE 1
#define WPAD_DEV_CLASSIC 2
#define WPAD_DEV_FUTURE 251
#define WPAD_DEV_NOT_SUPPORTED 252
#define WPAD_DEV_NOT_FOUND 253
#define WPAD_DEV_NULL 254
#define WPAD_DEV_UNKNOWN 255

typedef void (*WPADCallback)(s32 chan, s32 result);
typedef void (*WPADExtensionCallback)(s32 chan, s32 devType);
typedef void (*WPADConnectCallback)(s32 chan, s32 result);
typedef void (*WPADSamplingCallback)(s32 chan);

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

typedef struct WPADGameInfo {
    u8 raw[0x38];
} WPADGameInfo;

typedef struct WPADInfo {
    BOOL dpd;
    BOOL speaker;
    BOOL attach;
    BOOL lowBat;
    BOOL nearempty;
    u8 battery;
    u8 led;
    u8 protocol;
    u8 firmware;
} WPADInfo;

typedef struct WPADCommand {
    u32 reportID;              // at 0x0
    u8 dataBuf[RPT_MAX_SIZE];  // at 0x4
    u16 dataLength;            // at 0x1A
    void *dstBuf;              // at 0x1C
    u16 readLength;            // at 0x20
    u32 readAddress;           // at 0x24
    WPADInfo *statusReportOut; // at 0x28
    WPADCallback cmdCB;        // at 0x2C
} WPADCommand;

typedef struct WPADCommandQueue {
    s8 front;            // at 0x0
    s8 back;             // at 0x1
    WPADCommand *buffer; // at 0x4
    u32 capacity;        // at 0x8
} WPADCommandQueue;

typedef struct WPADCB {
    WPADGameInfo gameInfo;             // at 0x0
    s32 gameInfoErr[2];                // at 0x38
    u8 rxBufMain[RX_BUFFER_SIZE];      // at 0x40
    u8 rxBufs[2][RX_BUFFER_SIZE];      // at 0xA0
    WPADCommandQueue stdCmdQueue;      // at 0x160
    WPADCommand stdCmdQueueList[24];   // at 0x16C
    WPADCommandQueue extCmdQueue;      // at 0x5EC
    WPADCommand extCmdQueueList[12];   // at 0x5F8
    WPADInfo wpInfo;                   // at 0x838
    WPADInfo *wpInfoOut;               // at 0x850
    u8 devConfig[0x2E];                // at 0x854
    u8 extConfig[0x1A];                // at 0x882
    WPADCallback cmdBlkCB;             // at 0x89C
    WPADExtensionCallback extensionCB; // at 0x8A0
    WPADConnectCallback connectCB;     // at 0x8A4
    WPADSamplingCallback samplingCB;   // at 0x8A8
    void *samplingBuf;                 // at 0x8AC
    u32 samplingBufIndex;              // at 0x8B0
    u32 samplingBufSize;               // at 0x8B4
    u32 dataFormat;                    // at 0x8B8
    s32 status;                        // at 0x8BC
    u8 statusReqBusy;                  // at 0x8C0
    u8 devType;                        // at 0x8C1
    u8 devMode;                        // at 0x8C2
    s8 devHandle;                      // at 0x8C3
    s32 UNK_0x8C4;
    u8 rxBufIndex;                     // at 0x8C8
    s8 UNK_0x8C9;
    u8 defaultDpdSize;                 // at 0x8CA
    u8 currentDpdCommand;              // at 0x8CB
    u8 pendingDpdCommand;              // at 0x8CC
    u8 radioQuality;                   // at 0x8CD
    u8 radioQualityOkMs;               // at 0x8CE
    u8 audioFrames;                    // at 0x8CF
    u32 motorBusy;                     // at 0x8D0
    BOOL motorRunning;                 // at 0x8D4
    BOOL used;                         // at 0x8D8
    BOOL handshakeFinished;            // at 0x8DC
    s32 configIndex;                   // at 0x8E0
    OSThreadQueue threadQueue;         // at 0x8E4
    s64 lastControllerDataUpdate;      // at 0x8F0
    u16 filterDiffDpd;                 // at 0x8F8
    u16 filterSameDpd;                 // at 0x8FA
    u16 filterDiffAcc;                 // at 0x8FC
    u16 filterSameAcc;                 // at 0x8FE
    u16 filterDiffExt;                 // at 0x900
    u16 filterSameExt;                 // at 0x902
    s64 lastReportSendTime;            // at 0x908
    u8 UNK_0x910;
    u8 calibrated;                     // at 0x911
    u16 comboHeld;                     // at 0x912
    u8 encryptionKey[16];              // at 0x914
    u8 decryptAddTable[8];             // at 0x924
    u8 decryptXorTable[8];             // at 0x92C
    u8 wmReadDataBuf[64];              // at 0x934
    u8 *wmReadDataPtr;                 // at 0x974
    u32 wmReadAddress;                 // at 0x978
    int wmReadHadError;                // at 0x97C
    u16 wmReadLength;                  // at 0x980
    s8 UNK_0x982;
    u8 radioSensitivity;               // at 0x983
    u16 copyOutCount;                  // at 0x984
    u8 sleeping;                       // at 0x986
    u8 lastReportID;                   // at 0x987
    WPADCallback getInfoCB;            // at 0x988
    u8 getInfoBusy;                    // at 0x98C
    u8 UNK_0x98F[0x9A0 - 0x990];
} WPADCB;

extern WPADCB *_wpdcb[WPAD_MAX_CONTROLLERS];

extern void WPADiClearQueue(WPADCommandQueue *pQueue);
extern BOOL WPADiSendSetReportType(WPADCommandQueue *pQueue, s32 format, WPADCallback pCallback);
extern BOOL WPADiSendWriteDataCmd(WPADCommandQueue *pQueue, u8 cmd, u32 address, WPADCallback pCallback);
extern BOOL WPADiSendWriteData(WPADCommandQueue *pQueue, const void *pBuf, u16 len, u32 address, WPADCallback pCallback);
extern BOOL WPADiSendReadData(WPADCommandQueue *pQueue, void *pBuf, u16 len, u32 address, WPADCallback pCallback);
extern void WPADiCreateKey(s32 chan);
extern void WPADiCreateKeyFor3rd(s32 chan);

static u8 _extCnt[WPAD_MAX_CONTROLLERS];
static u8 _extMode[WPAD_MAX_CONTROLLERS];
static u8 _extType[WPAD_MAX_CONTROLLERS];

void abortInitExtension(s32 chan, s32 result);
void abortInitExtension(s32 chan, s32 result) {
    WPADCB *p = _wpdcb[chan];
    u8 devType;
    if (result != WPAD_ERR_OK) {
        WPADiClearQueue(&p->extCmdQueue);
        if (result == WPAD_ERR_NO_CONTROLLER) {
            devType = WPAD_DEV_NOT_FOUND;
            goto set_dev_type;
        } else if (p->wpInfo.attach) {
            if (_extCnt[chan]++ < 32) {
                p = _wpdcb[chan];
                WPADiClearQueue(&p->extCmdQueue);
                WPADiSendSetReportType(&p->extCmdQueue, p->dataFormat, abortInitExtension);
                WPADiSendWriteDataCmd(&p->extCmdQueue, 0x55, 0x04A400F0, abortInitExtension);
                WPADiSendWriteDataCmd(&p->extCmdQueue, 0x00, 0x04A400FB, abortInitExtension);
                WPADiSendReadData(&p->extCmdQueue, p->wmReadDataBuf, 2, 0x04A400FE, abortInitExtension);
            } else {
                devType = WPAD_DEV_NOT_SUPPORTED;
                goto set_dev_type;
            }
        } else {
            WPADiSendSetReportType(&p->extCmdQueue, p->dataFormat, NULL);
        }
    }
    return;

set_dev_type:
    p->devType = devType;
    if (p->extensionCB != NULL) {
        p->extensionCB(chan, devType);
    }
}

void getExtType(s32 chan, s32 result);
void getExtType(s32 chan, s32 result) {
    WPADCB *p = _wpdcb[chan];
    u8 *buf = p->wmReadDataPtr;
    WPADCommandQueue *pQueue = &p->extCmdQueue;

    if (result == WPAD_ERR_OK) {
        _extMode[chan] = buf[0];
        switch (buf[1]) {
            case 0:
                _extType[chan] = WPAD_DEV_FREESTYLE;
                break;
            case 1:
                _extType[chan] = WPAD_DEV_CLASSIC;
                break;
            default:
                _extType[chan] = WPAD_DEV_FUTURE;
                break;
        }

        if (_extType[chan] == WPAD_DEV_CLASSIC && (_extMode[chan] < 1 || _extMode[chan] > 3)) {
            _extType[chan] = WPAD_DEV_NOT_SUPPORTED;
        }

        DEBUGPrint("type : %d\n", _extType[chan]);
        DEBUGPrint("mode : %d\n", _extMode[chan]);

        if (_extType[chan] == WPAD_DEV_FUTURE || _extType[chan] == WPAD_DEV_NOT_SUPPORTED) {
            p->devType = _extType[chan];
            p->devMode = _extMode[chan];
            if (p->extensionCB != NULL) {
                p->extensionCB(chan, p->devType);
            }
        } else if (_extType[chan] == WPAD_DEV_FREESTYLE || _extType[chan] == WPAD_DEV_CLASSIC) {
            WPADiSendWriteDataCmd(pQueue, 0xAA, 0x04A400F0, abortInitExtension);
            WPADiCreateKey(chan);
            WPADiSendWriteData(pQueue, &p->encryptionKey[0], 6, 0x04A40040, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[6], 6, 0x04A40046, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[12], 4, 0x04A4004C, abortInitExtension);
            WPADiSendReadData(pQueue, p->wmReadDataBuf, 0x20, 0x04A40020, (WPADCallback)p->extensionCB);
        } else {
            WPADiSendWriteDataCmd(pQueue, 0xAA, 0x04A400F0, abortInitExtension);
            WPADiCreateKeyFor3rd(chan);
            WPADiSendWriteData(pQueue, &p->encryptionKey[0], 6, 0x04A40040, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[6], 6, 0x04A40046, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[12], 4, 0x04A4004C, abortInitExtension);
            WPADiSendReadData(pQueue, p->wmReadDataBuf, 0x20, 0x04A40020, (WPADCallback)p->extensionCB);
        }
    } else {
        p->devType = WPAD_DEV_NOT_SUPPORTED;
        p->devMode = 0;
    }
}

void getGameInfo(s32 chan, s32 result, u8 idx);
void getGameInfo(s32 chan, s32 result, u8 idx) {
    WPADCB *p = _wpdcb[chan];
    u8 *buf = p->wmReadDataPtr;
    s32 i;
    u8 sum = 0;

    if (result == WPAD_ERR_OK) {
        for (i = 0; i < 0x2F; i++) {
            sum += buf[i];
        }
        sum += 0x55;
        if (buf[0x2F] == sum) {
            memcpy(&p->gameInfo, buf, sizeof(WPADGameInfo));
            p->gameInfoErr[idx] = WPAD_ERR_OK;
        } else {
            p->gameInfoErr[idx] = WPAD_ERR_INVALID;
        }
    }
}
