#pragma warn_unusedvar off
#pragma warn_unusedarg off
#pragma warn_implicitconv off
#define VERSION_RSPE01_01 1
#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#define ROUND_UP(x, align) (((x) + ((align) - 1)) & ~((align) - 1))
#define ROUND_DOWN(x, align) ((x) & ~((align) - 1))
#define SC_MOTOR_OFF 0
#define SC_MOTOR_ON 1
#define OS_SD_EVENT_FATAL 0
#define OS_SD_EVENT_1 1
#define OS_SD_EVENT_SHUTDOWN 2
#define OS_SD_EVENT_3 3
#define OS_SD_EVENT_RESTART 4
#define OS_SD_EVENT_RETURN_TO_MENU 5
#define OS_SD_EVENT_LAUNCH_APP 6
#define OS_SD_PASS TRUE
typedef u8 BD_ADDR[6];
typedef u8 *BD_ADDR_PTR;
typedef s32 WUDLibStatus;
typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;
typedef struct SCIdleModeInfo {
    u8 standby;
    u8 led;
} SCIdleModeInfo;
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void OSReport(const char *fmt, ...);

extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, s32 val, u32 n);
extern s32 memcmp(const void *a, const void *b, u32 n);
extern char *strncpy(char *dst, const char *src, u32 n);

#define ALIGN(x) __attribute__((aligned(x)))
#define DECOMP_INLINE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(low, high, x) ((x) > (high) ? (high) : ((x) < (low) ? (low) : (x)))
#define RVL_LIB_VERSION(lib, date, time, ver) \
    static const char *__##lib##Version = "<< RVL_SDK - " #lib " \trelease build: " date " " time " (" ver ") >>"

typedef u8 UINT8;
typedef u16 UINT16;
typedef u32 UINT32;
typedef s8 INT8;
typedef s16 INT16;
typedef s32 INT32;

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(msec) ((u32)(msec) * (OS_TIMER_CLOCK / 1000))
#define OSSecondsToTicks(sec) ((u32)(sec) * OS_TIMER_CLOCK)

typedef struct OSAlarm {
    u8 pad[0x30];
} OSAlarm;

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);
typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);
typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 prio;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

#define OS_SHUTDOWN_EVENT_FATAL 0
#define OS_SHUTDOWN_EVENT_SHUTDOWN 2
#define OS_SHUTDOWN_EVENT_RESTART 4
#define OS_SHUTDOWN_EVENT_RETURN_TO_MENU 5
#define OS_SHUTDOWN_EVENT_LAUNCH_APP 6

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSRegisterVersion(const char *id);
extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetPeriodicAlarm(OSAlarm *alarm, s64 start, s64 period, OSAlarmHandler handler);
extern void OSCancelAlarm(OSAlarm *alarm);
extern s64 OSGetTime(void);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
extern void OSResetSystem(s32 reset, u32 resetCode, BOOL forceMenu);
extern void OSShutdownSystem(void);
extern void OSSwitchFiberEx(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *pc, void *sp);
extern void *OSGetAppGamename(void);
extern u8 OSGetAppType(void);
extern u32 __OSIsReturnToMenuForError(void);
extern void __OSClearResetSwitch(void);
extern void VIResetDimmingCount(void);
extern BOOL VIEnableDimming(BOOL enable);
extern void *OSAllocFromMEM1ArenaLo(u32 size, u32 align);

// SC
#define SC_STATUS_OK 0
#define SC_STATUS_BUSY 1
#define SC_STATUS_FATAL 2
#define SC_SENSOR_BAR_BOTTOM 0
#define SC_SENSOR_BAR_TOP 1
#define SC_BT_MAX_DEV_ENTRY 16
#define SC_BT_MAX_DEV_ENTRY_STD 10
#define SC_BT_MAX_DEV_ENTRY_SMP 6

typedef void (*SCFlushCallback)(u32 result);

typedef struct SCBtDeviceInfo {
    u8 addr[6];
    u8 name[64];
} SCBtDeviceInfo;

typedef struct SCBtDeviceInfoArray {
    u8 numRegist;
    union {
        struct {
            SCBtDeviceInfo regist[10];
            SCBtDeviceInfo active[6];
        };
        SCBtDeviceInfo devices[16];
    };
} SCBtDeviceInfoArray;

extern void SCInit(void);
extern u32 SCCheckStatus(void);
extern u8 SCGetBtDpdSensibility(void);
extern u8 SCGetWpadSensorBarPosition(void);
extern u8 SCGetWpadMotorMode(void);
extern u8 SCGetWpadSpeakerVolume(void);
extern u8 SCGetIdleMode(void *mode);
extern BOOL SCGetBtDeviceInfoArray(SCBtDeviceInfoArray *info);
extern BOOL SCSetBtDeviceInfoArray(const SCBtDeviceInfoArray *info);
extern void SCFlushAsync(SCFlushCallback callback);

// WUD
#define WUD_MAX_DEV_ENTRY 16
#define WUD_MAX_DEV_ENTRY_FOR_STD 10
#define WUD_MAX_DEV_ENTRY_FOR_SMP 6
#define WUD_LIB_STATUS_0 0
#define WUD_LIB_STATUS_1 1
#define WUD_LIB_STATUS_2 2
#define WUD_LIB_STATUS_3 3
#define WUD_LIB_STATUS_4 4

#define WUD_LIB_STATUS_5 5
#define OS_TICKS_TO_SEC(x) ((x) / OS_TIMER_CLOCK)
#define OS_SEC_TO_TICKS(x) ((u32)(x) * OS_TIMER_CLOCK)
#define OS_MSEC_TO_TICKS(x) ((u32)(x) * (OS_TIMER_CLOCK / 1000))
#define OSPhysicalToCached(paddr) ((void *)((u32)(paddr) + 0x80000000))
#define OS_PHYS_WIFI_AFH_CHANNEL 0x31A2
#define DECOMP_FORCEACTIVE(...)
extern s64 __OSGetSystemTime(void);
extern SCBtDeviceInfoArray _scArray;
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void BTA_HhGetAclQueueInfo(void);
#define BD_ADDR_LEN 6
#define WUD_BDCPY(dst, src) memcpy((dst), (src), BD_ADDR_LEN)
#define WUD_BDCMP(a, b) memcmp((a), (b), BD_ADDR_LEN)
extern void BTA_DmSendHciReset(void);
extern BOOL WUDStartSyncSimple(void);
extern u8 *_WUDGetDevAddr(u8 handle);
extern u8 btm_remove_acl(u8 *bda);
extern u8 *WUDiGetDevAddr(u8 handle);
extern s32 WUDGetAllocatedMemSize(void);

extern void *WUDiGetDevInfoByIndex(s32 idx);
extern BOOL WUDIsBusy(void);
extern u8 WUDGetBufferStatus(void);
extern u8 *WUDiGetDevAddr(u8 handle);
extern BOOL WUDiGetDevSmpFlag(u8 *addr);
extern u8 WUDiGetDevHandle(u8 *addr);
extern void WUDiMoveTopOfDisconnectedStdDevice(u8 *addr);
extern void WUDiMoveTopOfDisconnectedSmpDevice(u8 *addr);
extern void WUDiMoveBottomStdDevInfoPtr(void *info);
extern void WUDiMoveBottomSmpDevInfoPtr(void *info);
#define WUD_CHAN0 0
#define WUD_CHAN1 1
#define WUD_CHAN2 2
#define WUD_CHAN3 3
#define WUD_CHAN_INVALID -1
#define WUD_DEV_HANDLE_INVALID -1
#define WUD_RESULT_SYNC_BUSY -1
#define WUD_RESULT_SYNC_WAITING 0
#define WUD_RESULT_SYNC_DONE 1

typedef void *(*WUDAllocFunc)(u32 size);
typedef BOOL (*WUDFreeFunc)(void *ptr);
typedef void (*WUDSyncDeviceCallback)(s32 result, s32 num);
typedef void (*WUDClearDeviceCallback)(s32 result);
typedef void (*WUDHidRecvCallback)(u8 devHandle, u8 *pReport, u16 len);
typedef void (*WUDHidConnCallback)(u8 devHandle, u8 isOpen);

extern WUDClearDeviceCallback WUDSetClearDeviceCallback(WUDClearDeviceCallback cb);
extern WUDSyncDeviceCallback WUDSetSyncDeviceCallback(WUDSyncDeviceCallback cb);
extern BOOL SCSetWpadSpeakerVolume(u8 volume);
extern BOOL SCSetWpadMotorMode(u8 mode);
extern u8 _WUDGetLinkNumber(void);
#define ACRReadReg(reg) (*(volatile u32 *)(0xCD000000 + (reg)))
#define ACRWriteReg(reg, val) (*(volatile u32 *)(0xCD000000 + (reg)) = (val))
#define ACR_GPIO1BOUT 0xC0
#define GPIO_SENSORBAR (1 << 8)
extern void __VIResetRFIdle(void);
extern u16 _WUDGetQueuedSize(s8 handle);
extern u16 _WUDGetNotAckedSize(s8 handle);

extern BOOL WUDInit(void);

extern void WUDRegisterAllocator(WUDAllocFunc alloc, WUDFreeFunc free);

extern void WUDShutdown(void);
extern s32 WUDGetStatus(void);

extern void WUDSetSniffMode(u8 *addr, s32 interval);
extern WUDSyncDeviceCallback WUDSetSyncSimpleCallback(WUDSyncDeviceCallback cb);
extern BOOL WUDStartSyncDevice(void);
extern BOOL WUDStartFastSyncSimple(void);
extern BOOL WUDStopSyncSimple(void);
extern BOOL WUDStartClearDevice(void);
extern BOOL WUDSetDisableChannel(s8 afhChannel);
extern WUDHidRecvCallback WUDSetHidRecvCallback(WUDHidRecvCallback cb);
extern WUDHidConnCallback WUDSetHidConnCallback(WUDHidConnCallback cb);
extern void WUDSetVisibility(u8 disc, u8 conn);
extern u8 WUDGetConnectable(void);
extern u8 WUDGetDiscoverable(void);
extern void WUDiGetFirmwareVersion(void);

extern void WUDiRemoveDevice(u8 *addr);
extern void WUDiClearDevice(void);
extern s32 WUDiGetDevNumber(void);


extern void WUDiMoveTopSmpDevInfoPtr(void *info);
extern void WUDiMoveTopStdDevInfoPtr(void *info);
extern void *WUDiGetDevInfoByAddr(u8 *addr);


extern void WUDiUpdateDevice(void);

// BTE
typedef struct BT_HDR {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

extern void BTA_HhSendData(UINT8 dev_handle, BT_HDR *p_data);
extern void BTA_HhGetReport(UINT8 dev_handle, UINT8 r_type, UINT8 rpt_id, UINT16 buf_size);
extern void BTA_HhSetReport(UINT8 dev_handle, UINT8 r_type, BT_HDR *p_data);
extern void BTA_HhClose(UINT8 dev_handle);
extern void *GKI_getbuf(UINT16 size);
extern void BTM_ReadRSSI(UINT8 *remote_bda, void *p_cb);

// Misc
extern void DEBUGPrint(const char *fmt, ...);
extern void WPADiCreateKey(s32 chan);
extern void WPADiCreateKeyFor3rd(s32 chan);
extern void WPADiDecode(s32 chan, u8 *data, u16 length, u16 offset);

#ifndef RVL_SDK_WPAD_H
#define RVL_SDK_WPAD_H



#define WPAD_MAX_DPD_OBJECTS 4

#define WPAD_MIN_DPD_SENS 1
#define WPAD_MAX_DPD_SENS 5

#define WPAD_MAX_DPD_X 1023
#define WPAD_MAX_DPD_Y 767

#define WPAD_MAX_SPEAKER_VOLUME 127

#define WPAD_ADDR_LEN WUD_ADDR_LEN

extern u8 _scFlush;

typedef WUDAllocFunc WPADAllocFunc;
typedef WUDFreeFunc WPADFreeFunc;

typedef void (*WPADCallback)(s32 chan, s32 result);
typedef void (*WPADSamplingCallback)(s32 chan);
typedef void (*WPADConnectCallback)(s32 chan, s32 result);
typedef void (*WPADExtensionCallback)(s32 chan, s32 dev);

typedef WUDSyncDeviceCallback WPADSyncDeviceCallback;
typedef WUDClearDeviceCallback WPADClearDeviceCallback;
typedef SCFlushCallback WPADSaveCallback;

typedef enum {
    WPAD_LIB_STATUS_0 = WUD_LIB_STATUS_0,
    WPAD_LIB_STATUS_1 = WUD_LIB_STATUS_1,
    WPAD_LIB_STATUS_2 = WUD_LIB_STATUS_2,
    WPAD_LIB_STATUS_3 = WUD_LIB_STATUS_3,
    WPAD_LIB_STATUS_4 = WUD_LIB_STATUS_4
} WPADLibStatus;

typedef enum {
    WPAD_ERR_OK = 0,
    WPAD_ERR_NO_CONTROLLER = -1,
    WPAD_ERR_COMMUNICATION_ERROR = -2,
    WPAD_ERR_TRANSFER = -3,
    WPAD_ERR_INVALID = -4,
    WPAD_ERR_CORRUPTED = -7,

    WPAD_ERR_BUSY = WPAD_ERR_COMMUNICATION_ERROR
} WPADResult;

typedef enum {
    WPAD_SYNC_BUSY = WUD_RESULT_SYNC_BUSY,
    WPAD_SYNC_WAITING = WUD_RESULT_SYNC_WAITING,
    WPAD_SYNC_DONE = WUD_RESULT_SYNC_DONE
} WPADSyncResult;

typedef enum {
    WPAD_CHAN0,
    WPAD_CHAN1,
    WPAD_CHAN2,
    WPAD_CHAN3,

    WPAD_MAX_CONTROLLERS,
    WPAD_CHAN_INVALID = -1
} WPADChannel;

typedef enum {
    // Wii Remote (Core)
    WPAD_BUTTON_LEFT = (1 << 0),
    WPAD_BUTTON_RIGHT = (1 << 1),
    WPAD_BUTTON_DOWN = (1 << 2),
    WPAD_BUTTON_UP = (1 << 3),

    WPAD_BUTTON_A = (1 << 11),
    WPAD_BUTTON_B = (1 << 10),
    WPAD_BUTTON_1 = (1 << 9),
    WPAD_BUTTON_2 = (1 << 8),

    WPAD_BUTTON_PLUS = (1 << 4),
    WPAD_BUTTON_MINUS = (1 << 12),
    WPAD_BUTTON_HOME = (1 << 15),

    // Nunchuk (Free Style)
    WPAD_BUTTON_FS_Z = (1 << 13),
    WPAD_BUTTON_FS_C = (1 << 14),

    // Classic Controller
    WPAD_BUTTON_CL_LEFT = (1 << 1),
    WPAD_BUTTON_CL_RIGHT = (1 << 15),
    WPAD_BUTTON_CL_DOWN = (1 << 14),
    WPAD_BUTTON_CL_UP = (1 << 0),

    WPAD_BUTTON_CL_A = (1 << 4),
    WPAD_BUTTON_CL_B = (1 << 6),
    WPAD_BUTTON_CL_X = (1 << 3),
    WPAD_BUTTON_CL_Y = (1 << 5),
    WPAD_BUTTON_CL_ZL = (1 << 7),
    WPAD_BUTTON_CL_ZR = (1 << 2),

    WPAD_BUTTON_CL_L = (1 << 13),
    WPAD_BUTTON_CL_R = (1 << 9),

    WPAD_BUTTON_CL_PLUS = (1 << 10),
    WPAD_BUTTON_CL_MINUS = (1 << 12),
    WPAD_BUTTON_CL_HOME = (1 << 11)
} WPADButton;

typedef enum {
    WPAD_DEV_CORE,
    WPAD_DEV_FREESTYLE,
    WPAD_DEV_CLASSIC,

    WPAD_DEV_FUTURE = 251,
    WPAD_DEV_NOT_SUPPORTED = 252,
    WPAD_DEV_NOT_FOUND = 253,
    WPAD_DEV_NULL = 254,
    WPAD_DEV_UNKNOWN = 255
} WPADDeviceType;

typedef enum {
    WPAD_FMT_CORE_BTN,
    WPAD_FMT_CORE_BTN_ACC,
    WPAD_FMT_CORE_BTN_ACC_DPD,

    WPAD_FMT_FS_BTN,
    WPAD_FMT_FS_BTN_ACC,
    WPAD_FMT_FS_BTN_ACC_DPD,

    WPAD_FMT_CLASSIC_BTN,
    WPAD_FMT_CLASSIC_BTN_ACC,
    WPAD_FMT_CLASSIC_BTN_ACC_DPD,

    WPAD_FMT_BTN_ACC_DPD_EXTENDED
} WPADDataFormat;

typedef enum {
    WPAD_DEV_MODE_NORMAL,
    WPAD_DEV_MODE_CLASSIC_REDUCED,
    WPAD_DEV_MODE_CLASSIC_EXTENDED,
    WPAD_DEV_MODE_CLASSIC_STANDARD
} WPADDeviceMode;

typedef enum {
    WPAD_MOTOR_STOP,
    WPAD_MOTOR_RUMBLE
} WPADMotorCommand;

typedef enum {
    WPAD_SPEAKER_OFF,
    WPAD_SPEAKER_ON,
    WPAD_SPEAKER_MUTE,
    WPAD_SPEAKER_UNMUTE,
    WPAD_SPEAKER_PLAY,
    WPAD_SPEAKER_5
} WPADSpeakerCommand;

typedef enum {
    WPAD_DPD_DISABLE = 0x00,
    WPAD_DPD_BASIC = 0x01,
    WPAD_DPD_STANDARD = 0x03,
    WPAD_DPD_EXTENDED = 0x05
} WPADDpdCommand;

typedef enum {
    WPAD_SENSOR_BAR_BOTTOM = SC_SENSOR_BAR_BOTTOM,
    WPAD_SENSOR_BAR_TOP = SC_SENSOR_BAR_TOP
} WPADSensorBarPos;

typedef enum {
    WPAD_MOTOR_OFF = SC_MOTOR_OFF,
    WPAD_MOTOR_ON = SC_MOTOR_ON
} WPADMotorMode;

typedef enum {
    WPAD_ACC_GRAVITY_UNIT_CORE,
    WPAD_ACC_GRAVITY_UNIT_FS
} WPADAccGravityUnitType;

typedef struct DPDObject {
    s16 x;      // at 0x0
    s16 y;      // at 0x2
    u16 size;   // at 0x4
    u8 traceId; // at 0x6
} DPDObject;

typedef struct DPDObjEx {
    s16 range_x1; // at 0x0
    s16 range_y1; // at 0x2
    s16 range_x2; // at 0x4
    s16 range_y2; // at 0x6
    u16 pixel;    // at 0x8
    s8 radius;    // at 0xA
} DPDObjEx;

typedef struct WPADInfo {
    BOOL dpd;       // at 0x0
    BOOL speaker;   // at 0x4
    BOOL attach;    // at 0x8
    BOOL lowBat;    // at 0xC
    BOOL nearempty; // at 0x10
    u8 battery;     // at 0x14
    u8 led;         // at 0x15
    u8 protocol;    // at 0x16
    u8 firmware;    // at 0x17
} WPADInfo;

typedef struct WPADStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29
} WPADStatus;

typedef struct WPADStatusEx {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29

    DPDObjEx exp[WPAD_MAX_DPD_OBJECTS]; // at 0x2A
} WPADStatusEx;

typedef struct WPADFSStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29

    s16 fsAccX;  // at 0x2A
    s16 fsAccY;  // at 0x2C
    s16 fsAccZ;  // at 0x2E
    s8 fsStickX; // at 0x30
    s8 fsStickY; // at 0x31
} WPADFSStatus;

typedef struct WPADCLStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[WPAD_MAX_DPD_OBJECTS]; // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29

    u16 clButton;  // at 0x2A
    s16 clLStickX; // at 0x2C
    s16 clLStickY; // at 0x2E
    s16 clRStickX; // at 0x30
    s16 clRStickY; // at 0x32
    u8 clTriggerL; // at 0x34
    u8 clTriggerR; // at 0x35
} WPADCLStatus;

typedef struct WPADAccGravityUnit {
    s16 x; // at 0x0
    s16 y; // at 0x2
    s16 z; // at 0x4
} WPADAccGravityUnit;

void WPADInit(void);
void WPADShutdown(void);

BOOL WPADStartSimpleSync(void);
BOOL WPADStartFastSimpleSync(void);
BOOL WPADStopSimpleSync(void);
BOOL WPADStartClearDevice(void);

WPADSyncDeviceCallback
WPADSetSimpleSyncCallback(WPADSyncDeviceCallback pCallback);

WPADClearDeviceCallback
WPADSetClearDeviceCallback(WPADClearDeviceCallback pCallback);

void WPADRegisterAllocator(WPADAllocFunc pAllocFunc, WPADFreeFunc pFreeFunc);
u32 WPADGetWorkMemorySize(void);

WPADLibStatus WPADGetStatus(void);
void WPADGetAddress(s32 chan, BD_ADDR_PTR pAddr);
u8 WPADGetSensorBarPosition(void);

void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAccGravityUnit* pAcc);

void WPADDisconnect(s32 chan);
s32 WPADProbe(s32 chan, s32* pDevType);

WPADSamplingCallback WPADSetSamplingCallback(s32 chan,
                                             WPADSamplingCallback pCallback);
WPADConnectCallback WPADSetConnectCallback(s32 chan,
                                           WPADConnectCallback pCallback);
WPADExtensionCallback WPADSetExtensionCallback(s32 chan,
                                               WPADExtensionCallback pCallback);

u32 WPADGetDataFormat(s32 chan);
s32 WPADSetDataFormat(s32 chan, u32 format);

s32 WPADGetInfoAsync(s32 chan, WPADInfo* pInfo, WPADCallback pCallback);

void WPADControlMotor(s32 chan, u32 command);
void WPADEnableMotor(BOOL enable);
BOOL WPADIsMotorEnabled(void);

s32 WPADControlLed(s32 chan, u8 flags, WPADCallback pCallback);

BOOL WPADSaveConfig(WPADSaveCallback pCallback);

void WPADRead(s32 chan, WPADStatus* pStatus);
void WPADSetAutoSamplingBuf(s32 chan, void* pBuffer, u32 len);

BOOL WPADIsSpeakerEnabled(s32 chan);
s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback pCallback);
u8 WPADGetSpeakerVolume(void);
void WPADSetSpeakerVolume(u8 volume);

BOOL WPADCanSendStreamData(s32 chan);
s32 WPADSendStreamData(s32 chan, void* pData, u16 len);

u8 WPADGetDpdSensitivity(void);
BOOL WPADSetSensorBarPower(BOOL enable);
BOOL WPADIsDpdEnabled(s32 chan);
s32 WPADControlDpd(s32 chan, u32 command, WPADCallback pCallback);

void WPADRecalibrate(s32 chan);

//! /////////////////////////////////

s32 WPADReadFaceData(s32 chan, void* dst, u32 size, u32 src, WPADCallback cb);

//! /////////////////////////////////


#endif
#ifndef RVL_SDK_WPAD_HID_PARSER_H
#define RVL_SDK_WPAD_HID_PARSER_H


#define RPT_REPORT_ID 0
#define RPT_MAX_SIZE 21

// Limits
#define RPTID_OUT_LO RPTID_SET_RUMBLE
#define RPTID_OUT_HI RPTID_SET_DPD_CSB

#define RPTID_IN_LO RPTID_STATUS
#define RPTID_IN_HI RPTID_DATA_BTN_ACC_DPD18_2

// All outgoing reports
#define RPT_OUT_FLAGS 1

#define RPT_OUT_FLAG_ENABLE_FEATURE 2
#define RPT_OUT_FLAG_REQUEST_ACK_RPT 1
#define RPT_OUT_FLAG_RUMBLE 0

// All incoming reports with Button data (all except 0x3d)
#define RPT_BTN0 1
#define RPT_BTN1 2

// All incoming reports with Accelerometer (Standard) data (0x31, 0x33, 0x35,
// 0x37)
#define RPT_ACC_OFFSET 1
#define RPT_ACC_SIZE 3

/**
 *
 * Outgoing reports (from POV of the host)
 *
 */
// Report 0x10: Set rumble status
#define RPTID_SET_RUMBLE 0x10
#define RPT10_SIZE 1

#define RPT10_RUMBLE 0

// Report 0x11: Set LED lights
#define RPTID_SET_PORT 0x11 // internally called SetPort
#define RPT11_SIZE 1

#define RPT11_LED 0

// Report 0x12: Set data reporting mode
#define RPTID_SET_DATA_REPORT_MODE 0x12
#define RPT12_SIZE 2

#define RPT12_CONT_REPORT 0
#define RPT12_DATA_REPORT_MODE 1

// Report 0x13: Enable IR camera
#define RPTID_ENABLE_DPD 0x13 // internally called the DPD
#define RPT13_SIZE 1

#define RPT13_DPD_ENABLE 0

// Report 0x14: Enable IR camera
#define RPTID_ENABLE_SPEAKER 0x14
#define RPT14_SIZE 1

#define RPT14_SPEAKER_ENABLE 0

// Report 0x15: Request status report
#define RPTID_REQUEST_STATUS 0x15
#define RPT15_SIZE 1

// Report 0x16: Write data
#define RPTID_WRITE_DATA 0x16
#define RPT16_SIZE RPT_MAX_SIZE

#define RPT16_DATA_DST_ADDRESS 0
#define RPT16_DATA_LENGTH 4
#define RPT16_DATA 5

// Report 0x17: Read data
#define RPTID_READ_DATA 0x17
#define RPT17_SIZE 6

#define RPT17_DATA_SRC_ADDRESS 0
#define RPT17_DATA_LENGTH 4

// Report 0x18: Send speaker data
#define RPTID_SEND_SPEAKER_DATA 0x18
#define RPT18_SIZE RPT_MAX_SIZE

#define RPT18_DATA_LENGTH 0
#define RPT18_DATA 1

// Report 0x19: Mute speaker
#define RPTID_MUTE_SPEAKER 0x19
#define RPT19_SIZE 1

#define RPT19_SPEAKER_MUTE 0

// Report 0x1A: WPADiSendDPDCSB (?)
#define RPTID_SEND_DPD_CSB 0x1A
#define RPT1A_SIZE 1

#define RPT1A_DPD_CSB 0

/**
 *
 * Incoming reports (from POV of the host)
 *
 */
// Report 0x20: Status report
#define RPTID_STATUS 0x20
#define RPT20_FLAGS 3
#define RPT20_PROTO_FW 5
#define RPT20_BATTERY 6

// Report 0x21: Read Wiimote data
#define RPTID_DATA_READ 0x21
#define RPT21_SIZE_ERR 3
#define RPT21_ADDR0 4
#define RPT21_ADDR1 5
#define RPT21_DATA 6

// Report 0x22: Acknowledgement and request result
#define RPTID_ACK 0x22
#define RPT22_ACKED_RPT_ID 3
#define RPT22_ERR_CODE 4

// Reports 0x23-0x2F: Unused

// Report 0x30: Buttons
#define RPTID_DATA_BTN 0x30

// Report 0x31: Buttons, Accelerometer (Standard)
#define RPTID_DATA_BTN_ACC 0x31

// Report 0x32: Buttons, Extension (8 bytes)
#define RPTID_DATA_BTN_EXT8 0x32
#define RPT32_EXT_OFFSET 3
#define RPT32_EXT_LENGTH 8

/**
 * Report 0x33: Buttons, Accelerometer (Standard), IR Camera (Standard, 12
 * bytes)
 */
#define RPTID_DATA_BTN_ACC_DPD12 0x33
#define RPT33_DPD_OFFSET 6
#define RPT33_DPD_LENGTH 12

// Report 0x34: Buttons, Extension (19 bytes)
#define RPTID_DATA_BTN_EXT19 0x34
#define RPT34_EXT_OFFSET 3
#define RPT34_EXT_LENGTH 19

// Report 0x35: Buttons, Accelerometer (Standard), Extension (16 bytes)
#define RPTID_DATA_BTN_ACC_EXT16 0x35
#define RPT35_EXT_OFFSET 6
#define RPT35_EXT_LENGTH 16

// Report 0x36: Buttons, IR Camera (Basic, 10 bytes), Extension (9 bytes)
#define RPTID_DATA_BTN_DPD10_EXT9 0x36
#define RPT36_DPD_OFFSET 3
#define RPT36_DPD_LENGTH 10
#define RPT36_EXT_OFFSET 13
#define RPT36_EXT_LENGTH 9

/**
 * Report 0x37: Buttons, Accelerometer (Standard), IR Camera (Basic, 10 bytes),
 * Extension (6 bytes)
 */
#define RPTID_DATA_BTN_ACC_DPD10_EXT9 0x37
#define RPT37_DPD_OFFSET 6
#define RPT37_DPD_LENGTH 10
#define RPT37_EXT_OFFSET 16
#define RPT37_EXT_LENGTH 6

// Report 0x38-0x3C: Unused

// Report 0x3D: Extension (21 bytes)
#define RPTID_DATA_EXT21 0x3D
#define RPT3D_EXT_OFFSET 1
#define RPT3D_EXT_LENGTH 21

/**
 * Report 0x3E: Buttons, Accelerometer (Interleaved 1), IR Camera (Full 1, 18
 * bytes)
 */
#define RPTID_DATA_BTN_ACC_DPD18_1 0x3E
#define RPT3E_DPD0 0
#define RPT3E_DPD0_OFFSET 4
#define RPT3E_DPD1 1
#define RPT3E_DPD1_OFFSET 13

/**
 * Report 0x3F: Buttons, Accelerometer (Interleaved 2), IR Camera (Full 2, 18
 * bytes)
 */
#define RPTID_DATA_BTN_ACC_DPD18_2 0x3F
#define RPT3F_DPD2 2
#define RPT3F_DPD2_OFFSET 4
#define RPT3F_DPD3 3
#define RPT3F_DPD3_OFFSET 13

s32 WPADiHIDParser(u8 port, u8* p_rpt);


#endif
#ifndef RVL_SDK_WPAD_MEM_H
#define RVL_SDK_WPAD_MEM_H



#define WM_MEM_ADDR(ADDR) ((ADDR) & 0xFFFF)

#define WM_EXT_REG_ADDR(TYPE, ADDR)                                            \
    (((ADDR) & 0xFFFF) | ((WPAD_EXT_REG_##TYPE) << 16) | (1 << 26))

typedef enum {
    WPAD_EXT_REG_SPEAKER = 0xA2,
    WPAD_EXT_REG_EXTENSION = 0xA4,
    WPAD_EXT_REG_MOTION_PLUS = 0xA6,
    WPAD_EXT_REG_DPD = 0xB0
} WPADExtRegType;

typedef struct WPADMemBlock {
    int at_0x00;          // at 0x00
    int at_0x04;          // at 0x04
    s16 at_0x08;          // at 0x08
    int at_0x0c;          // at 0x0C
    WPADCallback at_0x10; // at 0x10
} WPADMemBlock;

typedef struct WPADGameInfo {
    s64 timestamp;        // at 0x0
    u16 gameName[16 + 1]; // at 0x8
    char gameID[4];       // at 0x2A
    u8 gameType;          // at 0x2E
    u8 checksum;          // at 0x2F
    u8 UNK_0x30[8];
} WPADGameInfo;

extern WPADMemBlock _wmb[WPAD_MAX_CONTROLLERS];


#endif
#ifndef RVL_SDK_WPAD_INTERNAL_H
#define RVL_SDK_WPAD_INTERNAL_H

// Public API


#define RX_BUFFER_SIZE ROUND_UP(sizeof(WPADStatusEx), 32)

#define WPAD_CONFIG_BLOCK_CHECKSUM_BIAS 0x55
#define WPAD_MAX_CONFIG_BLOCKS 2

#define WPAD_DPD_CONFIG_BLOCK_CHECKSUM 10
#define WPAD_DPD_CONFIG_BLOCK_SIZE 11

#define WPAD_DEV_CONFIG_BLOCK_CHECKSUM 9
#define WPAD_DEV_CONFIG_BLOCK_SIZE 10

#define DPD_CFG_OBJ_BL 0
#define DPD_CFG_OBJ_BR 1
#define DPD_CFG_OBJ_TR 2
#define DPD_CFG_OBJ_TL 3

/*
 * Wiimote memory addresses
 */
// clang-format off
#define WM_ADDR_MEM_DEV_CONFIG_0 WM_MEM_ADDR(0x0000)
#define WM_ADDR_MEM_GAME_INFO_0  WM_MEM_ADDR(0x002A)
#define WM_ADDR_MEM_GAME_INFO_1  WM_MEM_ADDR(0x0062)
#define WM_ADDR_MEM_176C         WM_MEM_ADDR(0x176C)
#define WM_ADDR_MEM_1770         WM_MEM_ADDR(0x1770)
// clang-format on

/*
 * Wiimote extension register addresses
 */
// clang-format off
// Speaker register addresses
#define WM_REG_SPEAKER_01 WM_EXT_REG_ADDR(SPEAKER, 0x01)
#define WM_REG_SPEAKER_08 WM_EXT_REG_ADDR(SPEAKER, 0x08)
#define WM_REG_SPEAKER_09 WM_EXT_REG_ADDR(SPEAKER, 0x09)

// Extension register addresses
#define WM_REG_EXTENSION_CONFIG         WM_EXT_REG_ADDR(EXTENSION, 0x20)
#define WM_REG_EXTENSION_40             WM_EXT_REG_ADDR(EXTENSION, 0x40)
#define WM_REG_EXTENSION_CERT_PARAM     WM_EXT_REG_ADDR(EXTENSION, 0x50)
#define WM_REG_EXTENSION_F0             WM_EXT_REG_ADDR(EXTENSION, 0xF0)
#define WM_REG_EXTENSION_CERT_CHALLENGE WM_EXT_REG_ADDR(EXTENSION, 0xF1)
#define WM_REG_EXTENSION_F2             WM_EXT_REG_ADDR(EXTENSION, 0xF2)
#define WM_REG_EXTENSION_F3             WM_EXT_REG_ADDR(EXTENSION, 0xF3)
#define WM_REG_EXTENSION_EXT_TYPE_2     WM_EXT_REG_ADDR(EXTENSION, 0xF6)
#define WM_REG_EXTENSION_CERT_PROBE     WM_EXT_REG_ADDR(EXTENSION, 0xF7)
#define WM_REG_EXTENSION_FA             WM_EXT_REG_ADDR(EXTENSION, 0xFA)
#define WM_REG_EXTENSION_FB             WM_EXT_REG_ADDR(EXTENSION, 0xFB)
#define WM_REG_EXTENSION_DEV_MODE       WM_EXT_REG_ADDR(EXTENSION, 0xFE)
#define WM_REG_EXTENSION_ID_BYTE        WM_EXT_REG_ADDR(EXTENSION, 0xFF)

// IR camera register addresses
#define WM_REG_DPD_CONFIG_BLOCK_1 WM_EXT_REG_ADDR(DPD, 0x00)
#define WM_REG_DPD_CONFIG_BLOCK_2 WM_EXT_REG_ADDR(DPD, 0x1A)
#define WM_REG_DPD_30             WM_EXT_REG_ADDR(DPD, 0x30)
#define WM_REG_DPD_DATA_FORMAT    WM_EXT_REG_ADDR(DPD, 0x33)
// clang-format on

#define WM_EXTENSION_CONFIG_SIZE 0x20 // 0xA40020 - 0xA4003F

typedef enum {
    WPAD_STATE_EXT_UNINITIALIZED,
    WPAD_STATE_EXT_INITIALIZED,
    WPAD_STATE_EXT_ENCRYPTED,
    WPAD_STATE_EXT_ENCRYPTED_3RD
} WPADExtensionState;

typedef enum {
    WPAD_RADIO_QUALITY_GOOD, // 80+
    WPAD_RADIO_QUALITY_BAD   // 80-
    // if radioQuality calculation == 80, state stays the same
} WPADRadioQuality;

typedef enum {
    WPAD_ILBUF_NONE = 0,

    WPAD_ILBUF_BUF3E = (1 << 0),
    WPAD_ILBUF_BUF3F = (1 << 1),

    WPAD_ILBUF_ALL = WPAD_ILBUF_BUF3E | WPAD_ILBUF_BUF3F
} WPADInterleaveBufferFlags;

typedef struct WPADCommand {
    u32 reportID;              // at 0x0
    u8 dataBuf[RPT_MAX_SIZE];  // at 0x4
    u16 dataLength;            // at 0x1A
    void* dstBuf;              // at 0x1C
    u16 readLength;            // at 0x20
    u32 readAddress;           // at 0x24
    WPADInfo* statusReportOut; // at 0x28
    WPADCallback cmdCB;        // at 0x2C
} WPADCommand;

typedef struct WPADCommandQueue {
    s8 front;            // at 0x1
    s8 back;             // at 0x0
    WPADCommand* buffer; // at 0x4
    u32 capacity;        // at 0x8
} WPADCommandQueue;

typedef struct WPADDevConfig {
    DPDObject dpd[WPAD_MAX_DPD_OBJECTS]; // at 0x0

    s16 accX0g; // at 0x20
    s16 accY0g; // at 0x22
    s16 accZ0g; // at 0x24

    s16 accX1g; // at 0x26
    s16 accY1g; // at 0x28
    s16 accZ1g; // at 0x2A

    u8 motor;  // at 0x2C
    u8 volume; // at 0x2D
} WPADDevConfig;

typedef struct WPADExtConfig {
    union {
        struct WPADFSConfig {
            s16 stickXCenter; // at 0x0
            s16 at_0x02;      // at 0x2
            s16 at_0x04;      // at 0x4
            s16 stickYCenter; // at 0x6
            s16 at_0x08;      // at 0x8
            s16 at_0x0a;      // at 0xA

            s16 accX0g; // at 0xC
            s16 accY0g; // at 0xE
            s16 accZ0g; // at 0x10

            s16 accX1g; // at 0x12
            s16 accY1g; // at 0x14
            s16 accZ1g; // at 0x16
        } fs;

        struct WPADCLConfig {
            s16 lStickXCenter; // at 0x0
            s16 at_0x02;       // at 0x2
            s16 at_0x04;       // at 0x4
            s16 lStickYCenter; // at 0x6
            s16 at_0x08;       // at 0x8
            s16 at_0x0a;       // at 0xA

            s16 rStickXCenter; // at 0xC
            s16 at_0x0e;       // at 0xE
            s16 at_0x10;       // at 0x10
            s16 rStickYCenter; // at 0x12
            s16 at_0x14;       // at 0x14
            s16 at_0x16;       // at 0x16

            u8 triggerLZero; // at 0x18
            u8 triggerRZero; // at 0x19
        } cl;
    } u;
} WPADExtConfig;

typedef struct WPADCB {
    WPADGameInfo gameInfo; // at 0x0
    s32 UNK_0x38[2];
    u8 rxBufMain[RX_BUFFER_SIZE];    // at 0x40
    u8 rxBufs[2][RX_BUFFER_SIZE];    // at 0xA0
    WPADCommandQueue stdCmdQueue;    // at 0x160
    WPADCommand stdCmdQueueList[24]; // at 0x16C
    WPADCommandQueue extCmdQueue;    // at 0x5EC
#if defined(VERSION_RSPE01_00)
    WPADCommand extCmdQueueList[8]; // at 0x5F8
#elif defined(VERSION_RSPE01_01)
    WPADCommand extCmdQueueList[12]; // at 0x5F8
#endif
    WPADInfo wpInfo;                   // at 0x838
    WPADInfo* wpInfoOut;               // at 0x850
    WPADDevConfig devConfig;           // at 0x854
    WPADExtConfig extConfig;           // at 0x882
    WPADCallback cmdBlkCB;             // at 0x89C
    WPADExtensionCallback extensionCB; // at 0x8A0
    WPADConnectCallback connectCB;     // at 0x8A4
    WPADSamplingCallback samplingCB;   // at 0x8A8
    union {
        WPADStatus* samplingBuf;
        WPADStatusEx* samplingBufEx;
        WPADFSStatus* samplingBufFS;
        WPADCLStatus* samplingBufCL;
    }; // at 0x8AC
    u32 samplingBufIndex; // at 0x8B0
    u32 samplingBufSize;  // at 0x8B4
    u32 dataFormat;       // at 0x8B8
    s32 status;           // at 0x8BC
    u8 statusReqBusy;     // at 0x8C0
    u8 devType;           // at 0x8C1
    u8 devMode;           // at 0x8C2
    s8 devHandle;         // at 0x8C3
    s32 UNK_0x8C4;
    u8 rxBufIndex; // at 0x8C8
    s8 UNK_0x8C9;
    u8 defaultDpdSize;            // at 0x8CA
    u8 currentDpdCommand;         // at 0x8CB
    u8 pendingDpdCommand;         // at 0x8CC
    u8 radioQuality;              // at 0x8CD
    u8 radioQualityOkMs;          // at 0x8CE
    u8 audioFrames;               // at 0x8CF
    u32 motorBusy;                // at 0x8D0
    BOOL motorRunning;            // at 0x8D4
    BOOL used;                    // at 0x8D8
    BOOL handshakeFinished;       // at 0x8DC
    s32 configIndex;              // at 0x8E0
    OSThreadQueue threadQueue;    // at 0x8E4
    s64 lastControllerDataUpdate; // at 0x8F0
    u16 filterDiffDpd;            // at 0x8F8
    u16 filterSameDpd;            // at 0x8FA
    u16 filterDiffAcc;            // at 0x8FC
    u16 filterSameAcc;            // at 0x8FE
    u16 filterDiffExt;            // at 0x900
    u16 filterSameExt;            // at 0x902
    s64 lastReportSendTime;       // at 0x908
    u8 UNK_0x910;
    u8 calibrated;         // at 0x911
    u16 comboHeld;         // at 0x912
    u8 encryptionKey[16];  // at 0x914
    u8 decryptAddTable[8]; // at 0x924
    u8 decryptXorTable[8]; // at 0x92C
    u8 wmReadDataBuf[64];  // at 0x934
    u8* wmReadDataPtr;     // at 0x974
    u32 wmReadAddress;     // at 0x978
    int wmReadHadError;    // at 0x97C
    u16 wmReadLength;      // at 0x980
    s8 UNK_0x982;
    u8 radioSensitivity;    // at 0x983
    u16 copyOutCount;       // at 0x984
    u8 sleeping;            // at 0x986
    u8 lastReportID;        // at 0x987
    WPADCallback getInfoCB; // at 0x988
    u8 getInfoBusy;         // at 0x98C
    u8 UNK_0x98F[0x9A0 - 0x990];
} WPADCB;

extern WPADCB _wpd[WPAD_MAX_CONTROLLERS];
extern WPADCB* _wpdcb[WPAD_MAX_CONTROLLERS];

void WPADiInitSub(void);

void WPADiExcludeButton(s32 chan);
void WPADiCopyOut(s32 chan);

BOOL WPADiSendSetPort(WPADCommandQueue* pQueue, u8 port,
                      WPADCallback pCallback);
BOOL WPADiSendSetReportType(WPADCommandQueue* pQueue, s32 format,
                            WPADCallback pCallback);
BOOL WPADiSendEnableDPD(WPADCommandQueue* pQueue, BOOL enable,
                        WPADCallback pCallback);
BOOL WPADiSendEnableSpeaker(WPADCommandQueue* pQueue, BOOL enable,
                            WPADCallback pCallback);
BOOL WPADiSendGetContStat(WPADCommandQueue* pQueue, WPADInfo* pInfo,
                          WPADCallback pCallback);
BOOL WPADiSendWriteDataCmd(WPADCommandQueue* pQueue, u8 cmd, u32 addr,
                           WPADCallback pCallback);
BOOL WPADiSendWriteData(WPADCommandQueue* pQueue, const void* pSrc, u16 len,
                        u32 addr, WPADCallback pCallback);
BOOL WPADiSendReadData(WPADCommandQueue* pQueue, void* pDst, u16 len, u32 addr,
                       WPADCallback pCallback);
BOOL WPADiSendStreamData(WPADCommandQueue* pQueue, const void* pData, u16 len);
BOOL WPADiSendMuteSpeaker(WPADCommandQueue* pQueue, BOOL mute,
                          WPADCallback pCallback);
BOOL WPADiSendDPDCSB(WPADCommandQueue* pQueue, BOOL enable,
                     WPADCallback pCallback);

void WPADiClearQueue(WPADCommandQueue* pQueue);
BOOL WPADiPushCommand(WPADCommandQueue* pQueue, WPADCommand command);
BOOL WPADiGetCommand(const WPADCommandQueue* pQueue, WPADCommand* pCommand);
BOOL WPADiPopCommand(WPADCommandQueue* pQueue);

u16 _WPADGetStackBufferStatus(s32 chan);
u16 _WPADGetModuleBufferStatus(s32 chan);

void __WPADShutdown(void);
void __WPADReconnect(void);


#endif



#define DPD_CONFIG1_SIZE 9
#define DPD_CONFIG2_SIZE 2
#define SPK_CONFIG_SIZE 7

RVL_LIB_VERSION(WPAD, "May 17 2007", "01:52:03", "0x4199_60831");

WPADCB _wpd[WPAD_MAX_CONTROLLERS];
WPADCB* _wpdcb[WPAD_MAX_CONTROLLERS];

u8 __WPADiManageHandlerStack[0x1000] ALIGN(32);

s8 _dev_handle_index[32];
OSAlarm _managerAlarm;

u8 _sleepTime;
u8 _dpdSensitivity;
u8 _sensorBarPos;
u32 _rumble;
u8 _speakerVolume;
u8 _scFlush;
u8 _gametype;
const char* _gamecode;
u8 _chan_active_state[WPAD_MAX_CONTROLLERS];

static u8 _scSetting;
static u8 _shutdown;
static s8 _afhChannel;
static BOOL _initialized;
static u8 _rumbleCnt[WPAD_MAX_CONTROLLERS];
static u8 _extCnt[WPAD_MAX_CONTROLLERS];
static u16 _afhCnt;
static u8 _checkCnt;
static u16 _senseCnt;
static u8 _regShutdown;

static u16 __WPAD_acc_diff_count_threshold = 6;
static u16 __WPAD_dpd_diff_count_threshold = 4;
static u16 __WPAD_acc_hyst_count_threshold = 30;
static u16 __WPAD_dpd_hyst_count_threshold = 30;

static void WPADiConnCallback(UINT8 devHandle, u8 open);
static void WPADiRecvCallback(UINT8 devHandle, UINT8* pReport, UINT16 len);

static DECOMP_INLINE void WPADiDisconnect(s32 chan, BOOL sleep);
static void __SendData(s32 chan, WPADCommand command);

BOOL __CanPushCmdQueue(const WPADCommandQueue* pQueue, s8 num);
s8 __GetCmdNumber(const WPADCommandQueue* pQueue);

static void __SetScreenSaverFlag(BOOL disable);
static u8 __GetDpdSensitivity(void);
static u8 __GetSensorBarPosition(void);
static u32 __GetMotorMode(void);
static u8 __ClampSpeakerVolume(u8 volume);
static u8 __GetSpeakerVolume(void);

u16 _WPADGetStackBufferStatus(s32 chan);
u16 _WPADGetModuleBufferStatus(s32 chan);

static void* noAlloc(u32 size) {
#pragma unused(size)

    DEBUGPrint("No Alloc: Nothing to do!!!\n");
    return NULL;
}

static BOOL noFree(void* pBlock) {
#pragma unused(pBlock)

    DEBUGPrint("No Free: Nothing to do!!!\n");
    return FALSE;
}

static BOOL OnShutdown(BOOL final, u32 event) {
    BOOL result = FALSE;
    WUDLibStatus status = WUDGetStatus();

    if (!final) {
        if (status == WUD_LIB_STATUS_3) {
            switch (event) {
            case OS_SD_EVENT_FATAL: {
                DEBUGPrint("Deregister allocators because of fatal error.\n");
                WPADRegisterAllocator(&noAlloc, &noFree);

                // FALLTHROUGH
            }

            case OS_SD_EVENT_SHUTDOWN:
            case OS_SD_EVENT_3: {
                __WPADShutdown();
                result = FALSE;
                break;
            }

            case OS_SD_EVENT_1:
            case OS_SD_EVENT_RESTART:
            case OS_SD_EVENT_RETURN_TO_MENU:
            case OS_SD_EVENT_LAUNCH_APP: {
                __WPADReconnect();
                result = FALSE;
                break;
            }
            }

        } else if (status == WUD_LIB_STATUS_5) {
            WPADStopSimpleSync();
            result = FALSE;

        } else if (status == WUD_LIB_STATUS_4 || status == WUD_LIB_STATUS_1 ||
                   status == WUD_LIB_STATUS_2) {
            result = FALSE;

        } else if (status == WUD_LIB_STATUS_0) {
            result = TRUE;
        }
    } else {
        result = TRUE;
    }

_end:
    return result;
}

static OSShutdownFunctionInfo ShutdownFunctionInfo = {OnShutdown, 127};

static s32 WPADiSendData(s32 chan, WPADCommand command) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    s32 status;
    u8 statusReqBusy;

    enabled = OSDisableInterrupts();
    status = p->status;
    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_OK) {
        enabled = OSDisableInterrupts();
        statusReqBusy = p->statusReqBusy;
        OSRestoreInterrupts(enabled);

        if (statusReqBusy) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        } else {
            __SendData(chan, command);
        }
    } else if (status != WPAD_ERR_COMMUNICATION_ERROR &&
               status == WPAD_ERR_TRANSFER) {

        enabled = OSDisableInterrupts();
        p->status = WPAD_ERR_OK;
        OSRestoreInterrupts(enabled);
    }

    if (status == WPAD_ERR_COMMUNICATION_ERROR) {
        // clang-format off
        if ((s32)OS_TICKS_TO_SEC(__OSGetSystemTime() - p->lastReportSendTime) > 1 &&
            _sleepTime != 0)
        // clang-format on
        {
            if (!p->UNK_0x910) {
                p->lastReportSendTime = __OSGetSystemTime();
                WPADiDisconnect(chan, FALSE);
            } else {
                enabled = OSDisableInterrupts();
                p->status = WPAD_ERR_TRANSFER;
                OSRestoreInterrupts(enabled);
            }
        }
    }

    return status;
}

static void WPADiRadioSensitivity(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    u32 two = 2; // some define?
    u16 a;

    a = p->radioSensitivity * 9;
    a += (u16)(p->copyOutCount * 100 / two);
    a /= 10;
    a = MIN(100, a);

    p->radioSensitivity = a;
    p->copyOutCount = 0;

    if (p->radioQuality != WPAD_RADIO_QUALITY_GOOD) {
        if (a > 85) {
            p->radioQuality = WPAD_RADIO_QUALITY_GOOD;
            p->radioQualityOkMs = 0;
        } else if (a > 80) {
            p->radioQualityOkMs++;

            if (p->radioQualityOkMs >= 20) {
                p->radioQuality = WPAD_RADIO_QUALITY_GOOD;
                p->radioQualityOkMs = 0;
            }
        }
    } else if (a < 75) {
        p->radioQuality = WPAD_RADIO_QUALITY_BAD;
        p->radioQualityOkMs = 0;
    } else if (a < 80) {
        p->radioQualityOkMs++;

        if (p->radioQualityOkMs >= 1) {
            p->radioQuality = WPAD_RADIO_QUALITY_BAD;
            p->radioQualityOkMs = 0;
        }
    }
}

static u8 IsButtonChanged(u16 lhs, u16 rhs) {
    return lhs != rhs ? TRUE : FALSE;
}

static u8 IsAnalogChanged(s32 lhs, s32 rhs, s32 threshold) {
    s32 diff = lhs - rhs < 0 ? rhs - lhs : lhs - rhs;
    return diff > threshold ? TRUE : FALSE;
}

static BOOL IsControllerDataChanged(WPADCB* p, void* pLhs, void* pRhs) {
    WPADStatus* pLhsCR = (WPADStatus*)pLhs;
    WPADStatus* pRhsCR = (WPADStatus*)pRhs;
    u8 devMode = p->devMode;
    BOOL analogChanged;
    u8 changed;
    int i;

#define CALC_ANALOG_NOISE_ACC(CHANGED)                                         \
    if (CHANGED) {                                                             \
        p->filterDiffAcc++;                                                    \
                                                                               \
        if (p->filterDiffAcc > __WPAD_acc_diff_count_threshold) {              \
            p->filterDiffAcc = 0;                                              \
            p->filterSameAcc = 0;                                              \
            changed |= TRUE;                                                   \
        }                                                                      \
                                                                               \
    } else {                                                                   \
        p->filterSameAcc =                                                     \
            (p->filterSameAcc + 1) % __WPAD_acc_hyst_count_threshold;          \
                                                                               \
        if (p->filterSameAcc == __WPAD_acc_hyst_count_threshold - 1 &&         \
            p->filterDiffAcc > 0) {                                            \
                                                                               \
            p->filterDiffAcc--;                                                \
        }                                                                      \
    }

#define CALC_ANALOG_NOISE_DPD(CHANGED)                                         \
    if (CHANGED) {                                                             \
        p->filterDiffDpd++;                                                    \
                                                                               \
        if (p->filterDiffDpd > __WPAD_dpd_diff_count_threshold) {              \
            p->filterDiffDpd = 0;                                              \
            changed |= TRUE;                                                   \
        }                                                                      \
                                                                               \
    } else {                                                                   \
        p->filterSameDpd =                                                     \
            (p->filterSameDpd + 1) % __WPAD_dpd_hyst_count_threshold;          \
                                                                               \
        if (p->filterSameDpd == __WPAD_dpd_hyst_count_threshold - 1 &&         \
            p->filterDiffDpd > 0) {                                            \
                                                                               \
            p->filterDiffDpd--;                                                \
        }                                                                      \
    }

#define CALC_ANALOG_NOISE_EXT(CHANGED)                                         \
    if (CHANGED) {                                                             \
        p->filterDiffExt++;                                                    \
                                                                               \
        if (p->filterDiffExt > __WPAD_acc_diff_count_threshold) {              \
            p->filterDiffExt = 0;                                              \
            p->filterSameExt = 0;                                              \
            changed |= TRUE;                                                   \
        }                                                                      \
                                                                               \
    } else {                                                                   \
        p->filterSameExt =                                                     \
            (p->filterSameExt + 1) % __WPAD_acc_hyst_count_threshold;          \
                                                                               \
        if (p->filterSameExt == __WPAD_acc_hyst_count_threshold - 1 &&         \
            p->filterDiffExt > 0) {                                            \
                                                                               \
            p->filterDiffExt--;                                                \
        }                                                                      \
    }

    if (p->dataFormat == WPAD_FMT_CORE_BTN ||
        p->dataFormat == WPAD_FMT_CORE_BTN_ACC ||
        p->dataFormat == WPAD_FMT_CORE_BTN_ACC_DPD) {

        changed = IsButtonChanged(pLhsCR->button, pRhsCR->button);

        if (pLhsCR->err == WPAD_ERR_OK && pRhsCR->err == WPAD_ERR_OK) {
            CALC_ANALOG_NOISE_ACC(
                IsAnalogChanged(pLhsCR->accX, pRhsCR->accX, 12) |
                IsAnalogChanged(pLhsCR->accY, pRhsCR->accY, 12) |
                IsAnalogChanged(pLhsCR->accZ, pRhsCR->accZ, 12));

            for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
                CALC_ANALOG_NOISE_DPD(
                    IsAnalogChanged(pLhsCR->obj[i].x, pRhsCR->obj[i].x, 2) |
                    IsAnalogChanged(pLhsCR->obj[i].y, pRhsCR->obj[i].y, 2));
            }
        }
    } else if (p->dataFormat == WPAD_FMT_FS_BTN ||
               p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
               p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) {

        WPADFSStatus* pLhsFS = (WPADFSStatus*)pLhs;
        WPADFSStatus* pRhsFS = (WPADFSStatus*)pRhs;

        changed = IsButtonChanged(pLhsFS->button, pRhsFS->button);

        if (pLhsFS->err == WPAD_ERR_OK && pRhsFS->err == WPAD_ERR_OK) {
            CALC_ANALOG_NOISE_ACC(
                IsAnalogChanged(pLhsFS->accX, pRhsFS->accX, 12) |
                IsAnalogChanged(pLhsFS->accY, pRhsFS->accY, 12) |
                IsAnalogChanged(pLhsFS->accZ, pRhsFS->accZ, 12));

            for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
                CALC_ANALOG_NOISE_DPD(
                    IsAnalogChanged(pLhsFS->obj[i].x, pRhsFS->obj[i].x, 2) |
                    IsAnalogChanged(pLhsFS->obj[i].y, pRhsFS->obj[i].y, 2));
            }

            CALC_ANALOG_NOISE_EXT(
                IsAnalogChanged(pLhsFS->fsAccX, pRhsFS->fsAccX, 12) |
                IsAnalogChanged(pLhsFS->fsAccY, pRhsFS->fsAccY, 12) |
                IsAnalogChanged(pLhsFS->fsAccZ, pRhsFS->fsAccZ, 12));

            changed |= IsAnalogChanged(pLhsFS->fsStickX, pRhsFS->fsStickX, 1);
            changed |= IsAnalogChanged(pLhsFS->fsStickY, pRhsFS->fsStickY, 1);
        }
    } else {
        if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
            p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
            p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {

            WPADCLStatus* pLhsCL = (WPADCLStatus*)pLhs;
            WPADCLStatus* pRhsCL = (WPADCLStatus*)pRhs;

            s32 leftStickDiv;
            s32 rightStickDiv;
            s32 triggerDiv;
            switch (devMode) {
            case WPAD_DEV_MODE_CLASSIC_REDUCED: {
                leftStickDiv = 16;
                rightStickDiv = 32;
                triggerDiv = 8;
                break;
            }

            case WPAD_DEV_MODE_CLASSIC_STANDARD: {
                leftStickDiv = 4;
                rightStickDiv = 4;
                triggerDiv = 1;
                break;
            }

            default: {
                leftStickDiv = 1;
                rightStickDiv = 1;
                triggerDiv = 1;
                break;
            }
            }

            changed = IsButtonChanged(pLhsCL->button, pRhsCL->button);

            if (pLhsCL->err == WPAD_ERR_OK && pRhsCL->err == WPAD_ERR_OK) {
                CALC_ANALOG_NOISE_ACC(
                    IsAnalogChanged(pLhsCL->accX, pRhsCL->accX, 12) |
                    IsAnalogChanged(pLhsCL->accY, pRhsCL->accY, 12) |
                    IsAnalogChanged(pLhsCL->accZ, pRhsCL->accZ, 12));

                for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
                    CALC_ANALOG_NOISE_DPD(
                        IsAnalogChanged(pLhsCL->obj[i].x, pRhsCL->obj[i].x, 2) |
                        IsAnalogChanged(pLhsCL->obj[i].y, pRhsCL->obj[i].y, 2));
                }

                changed |= IsButtonChanged(pLhsCL->clButton, pRhsCL->clButton);

                changed |= IsAnalogChanged(pLhsCL->clLStickX / leftStickDiv,
                                           pRhsCL->clLStickX / leftStickDiv, 1);
                changed |= IsAnalogChanged(pLhsCL->clLStickY / leftStickDiv,
                                           pRhsCL->clLStickY / leftStickDiv, 1);

                changed |=
                    IsAnalogChanged(pLhsCL->clRStickX / rightStickDiv,
                                    pRhsCL->clRStickX / rightStickDiv, 1);
                changed |=
                    IsAnalogChanged(pLhsCL->clRStickY / rightStickDiv,
                                    pRhsCL->clRStickY / rightStickDiv, 1);

                changed |= IsAnalogChanged(pLhsCL->clTriggerL / triggerDiv,
                                           pRhsCL->clTriggerL / triggerDiv, 1);
                changed |= IsAnalogChanged(pLhsCL->clTriggerR / triggerDiv,
                                           pRhsCL->clTriggerR / triggerDiv, 1);
            }

        } else {
            changed = IsButtonChanged(pLhsCR->button, pRhsCR->button);

            if (pLhsCR->err == WPAD_ERR_OK && pRhsCR->err == WPAD_ERR_OK) {
                CALC_ANALOG_NOISE_ACC(
                    IsAnalogChanged(pLhsCR->accX, pRhsCR->accX, 12) |
                    IsAnalogChanged(pLhsCR->accY, pRhsCR->accY, 12) |
                    IsAnalogChanged(pLhsCR->accZ, pRhsCR->accZ, 12));

                for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
                    CALC_ANALOG_NOISE_DPD(
                        IsAnalogChanged(pLhsCR->obj[i].x, pRhsCR->obj[i].x, 2) |
                        IsAnalogChanged(pLhsCR->obj[i].y, pRhsCR->obj[i].y, 2));
                }
            }
        }
    }

    return changed;

#undef CALC_ANALOG_NOISE_EXT
#undef CALC_ANALOG_NOISE_ACC
#undef CALC_ANALOG_NOISE_DPD
}

static void CheckButtonCombination(s32 chan) {
    WPADCB* p = _wpdcb[chan];

    s8 pressed = -1;
    BOOL enabled = OSDisableInterrupts();

    u8 rxBufIndex = p->rxBufIndex != 0 ? 0 : 1;
    WPADStatus* pStatus = (WPADStatus*)p->rxBufs[rxBufIndex];

    if ((p->dataFormat == WPAD_FMT_FS_BTN ||
         p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
         p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) &&

        (pStatus->button == (WPAD_BUTTON_A | WPAD_BUTTON_B | WPAD_BUTTON_PLUS |
                             WPAD_BUTTON_MINUS))) {

        pressed = 1;
    }

    if ((p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
         p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
         p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD)) {

        WPADCLStatus* pStatusCL = (WPADCLStatus*)pStatus;

        if (pStatus->button == (WPAD_BUTTON_A | WPAD_BUTTON_B |
                                WPAD_BUTTON_PLUS | WPAD_BUTTON_MINUS)) {
            pressed = 1;
        }

        if (pStatus->err != WPAD_ERR_OK) {
            pressed = 0;
        } else if (pStatusCL->clButton ==
                   (WPAD_BUTTON_CL_A | WPAD_BUTTON_CL_B | WPAD_BUTTON_CL_PLUS |
                    WPAD_BUTTON_CL_MINUS)) {

            pressed = 1;
        }
    }

    if (pressed < 0) {
        p->comboHeld = 0;
    } else {
        p->comboHeld += pressed;
    }

    OSRestoreInterrupts(enabled);

    if (p->comboHeld > 600) {
        WPADRecalibrate(chan);
    }
}

static void WPADiCheckContInputs(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL changed = FALSE;
    BOOL screenSaver = FALSE;
    BOOL enabled;
    u8 rxBufIndex;
    WPADStatus* pStatus;
    WPADStatus* pStatusMain;

    if (p->status == WPAD_ERR_NO_CONTROLLER) {
        return;
    }

    enabled = OSDisableInterrupts();

    rxBufIndex = p->rxBufIndex != 0 ? 0 : 1;
    pStatus = (WPADStatus*)p->rxBufs[rxBufIndex];

    changed = IsControllerDataChanged(p, pStatus, p->rxBufMain);
    if (changed) {
        memcpy(p->rxBufMain, pStatus, RX_BUFFER_SIZE);
    }

    pStatusMain = (WPADStatus*)p->rxBufMain;
    if (pStatusMain->err != WPAD_ERR_OK) {
        memset(p->rxBufMain, 0, RX_BUFFER_SIZE);
    }

    OSRestoreInterrupts(enabled);

    CheckButtonCombination(chan);

    if (changed) {
        screenSaver = TRUE;
        p->lastControllerDataUpdate = __OSGetSystemTime();
    } else if (_sleepTime != 0) {
        s32 time =
            OS_TICKS_TO_SEC(__OSGetSystemTime() - p->lastControllerDataUpdate);

        if (time > _sleepTime * 60) {
            WPADiDisconnect(chan, TRUE);
        }
    }

    __SetScreenSaverFlag(screenSaver);
}

static BOOL WPADiProcessExtCommand(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    WPADCommand command;

    if (p->used) {
        if (WPADiGetCommand(&p->extCmdQueue, &command)) {

            if (command.reportID == RPTID_SET_DATA_REPORT_MODE ||
                p->wpInfo.attach) {

                if (WPADiSendData(chan, command) == WPAD_ERR_OK) {
                    WPADiPopCommand(&p->extCmdQueue);
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

static BOOL WPADiProcessCommand(s32 chan, BOOL prevSuccess) {
    WPADCB* p = _wpdcb[chan];
    WPADCommand command;

    if (p->used) {
        if (WPADiGetCommand(&p->stdCmdQueue, &command) &&
            WPADiSendData(chan, command) == WPAD_ERR_OK) {

            WPADiPopCommand(&p->stdCmdQueue);
            return TRUE;
        }
    }

    return FALSE;
}

static void WPADiContMapTableUpdate(void) {
    if (!_scFlush || SCCheckStatus() != SC_STATUS_OK) {
        return;
    }

    if (SCSetBtDeviceInfoArray(&_scArray) != TRUE) {
        return;
    }

    SCFlushAsync(NULL);

    _scFlush = FALSE;
}

static void WPADiGetScSettings(void) {
    if (!_scSetting || SCCheckStatus() != SC_STATUS_OK) {
        return;
    }

    _dpdSensitivity = __GetDpdSensitivity();
    _sensorBarPos = __GetSensorBarPosition();
    _rumble = __GetMotorMode();
    _speakerVolume = __GetSpeakerVolume();

    _scSetting = FALSE;
}

static void WPADiAfh(void) {
    BOOL enabled;
    u8* pWifiChannel;

    if (_afhCnt != 60000) {
        return;
    }

    pWifiChannel = OSPhysicalToCached(OS_PHYS_WIFI_AFH_CHANNEL);
    DCInvalidateRange(pWifiChannel, sizeof *pWifiChannel);

    DEBUGPrint("Check the update of WiFi using channel\n");

    if (_afhChannel != *pWifiChannel) {
        enabled = OSDisableInterrupts();
        _afhChannel = *pWifiChannel;
        OSRestoreInterrupts(enabled);

        DEBUGPrint("WiFi uses channel = %d\n", *pWifiChannel);
        WUDSetDisableChannel(_afhChannel);
    }
}

static void WPADiRumbleMotor(s32 chan, BOOL prevSuccess) {
    WPADCommand command;

    if (prevSuccess == TRUE || __GetCmdNumber(&_wpdcb[chan]->stdCmdQueue) > 0) {
        _wpdcb[chan]->motorBusy = FALSE;

    } else if (_rumbleCnt[chan] == 5) {
        _wpdcb[chan]->motorBusy = FALSE;

        command.reportID = RPTID_SET_RUMBLE;
        command.dataLength = RPT10_SIZE;
        command.dataBuf[RPT10_RUMBLE] = FALSE;
        command.cmdCB = NULL;

        __SendData(chan, command);
    }

    _rumbleCnt[chan] = _wpdcb[chan]->motorBusy ? _rumbleCnt[chan] + 1 : 0;
}

static void WPADiManageHandler(OSAlarm* pAlarm, OSContext* pContext) {
    WPADLibStatus status = WPADGetStatus();
    s32 chan;
    BOOL success;

    if (status != WPAD_LIB_STATUS_3) {
        if (status == WPAD_LIB_STATUS_2 && !_initialized) {
            _initialized = TRUE;

            WUDSetHidConnCallback(WPADiConnCallback);
            WUDSetHidRecvCallback(WPADiRecvCallback);
        }

        return;
    }

    for (chan = WPAD_CHAN0; chan < WPAD_MAX_CONTROLLERS; chan++) {
        success = FALSE;

        if (_extCnt[chan] == 5) {
            success |= WPADiProcessExtCommand(chan);

            if (success) {
                _extCnt[chan] = 0;
            }
        }

        if (!success) {
            success |= WPADiProcessCommand(chan, success);
        }

        if (_wpdcb[chan]->status != WPAD_ERR_NO_CONTROLLER) {
            WPADiRumbleMotor(chan, success);
        }

        if (_checkCnt == 5) {
            WPADiCheckContInputs(chan);
        }

        if (_senseCnt == 10) {
            WPADiRadioSensitivity(chan);
        }

        _extCnt[chan] = _extCnt[chan] == 5 ? _extCnt[chan] : _extCnt[chan] + 1;
    }

    WPADiAfh();

    _senseCnt = _senseCnt == 10 ? 0 : _senseCnt + 1;
    _checkCnt = _checkCnt == 5 ? 0 : _checkCnt + 1;
    _afhCnt = _afhCnt == 60000 ? 0 : _afhCnt + 1;

    WPADiContMapTableUpdate();
    WPADiGetScSettings();

    BTA_HhGetAclQueueInfo();
}

static void WPADiManageHandler0(OSAlarm* pAlarm, OSContext* pContext) {
    OSSwitchFiberEx((u32)pAlarm, (u32)pContext, 0, 0, WPADiManageHandler,
                    __WPADiManageHandlerStack +
                        sizeof(__WPADiManageHandlerStack));
}

static void __ClearControlBlock(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    WPADStatus* pStatus;

    p->rxBufIndex = 0;
    p->wpInfoOut = NULL;

    p->motorRunning = FALSE;

    p->cmdBlkCB = NULL;
    p->extensionCB = NULL;
    p->samplingCB = NULL;

    p->samplingBuf = NULL;
    p->samplingBufIndex = 0;
    p->samplingBufSize = 0;

    p->dataFormat = WPAD_FMT_CORE_BTN;
    p->status = WPAD_ERR_NO_CONTROLLER;
    p->devType = WPAD_DEV_NOT_FOUND;
    p->devMode = WPAD_DEV_MODE_NORMAL;

    p->calibrated = FALSE;
    p->comboHeld = 0;

    p->statusReqBusy = FALSE;

    p->defaultDpdSize = 12;
    p->currentDpdCommand = WPAD_DPD_DISABLE;
    p->pendingDpdCommand = 0;

    p->filterDiffDpd = 0;
    p->filterSameDpd = 0;
    p->filterDiffAcc = 0;
    p->filterSameAcc = 0;
    p->filterDiffExt = 0;
    p->filterSameExt = 0;

    p->lastControllerDataUpdate = __OSGetSystemTime();
    p->lastReportSendTime = __OSGetSystemTime();
    p->UNK_0x910 = 0;
    p->UNK_0x8C9 = 0;
    p->UNK_0x8C4 = 0;
    p->wmReadDataPtr = NULL;
    p->wmReadAddress = 0;
    p->wmReadLength = 0;
    p->wmReadHadError = 0;
    p->devHandle = WUD_DEV_HANDLE_INVALID;
    p->used = FALSE;
    p->handshakeFinished = FALSE;
    p->configIndex = 0;
    p->radioQuality = WPAD_RADIO_QUALITY_BAD;
    p->radioQualityOkMs = 0;
    p->audioFrames = 0;
    p->UNK_0x982 = 0;
    p->radioSensitivity = 0;
    p->copyOutCount = 0;
    p->sleeping = TRUE;
    p->getInfoBusy = FALSE;
    p->getInfoCB = NULL;

    memset(&p->wpInfo, 0, sizeof(p->wpInfo));
    memset(&p->wmReadDataBuf, 0, sizeof(p->wmReadDataBuf));

    memset(p->rxBufs, 0, sizeof(p->rxBufs));
    memset(p->rxBufMain, 0, RX_BUFFER_SIZE);

    memset(&p->devConfig, 0, sizeof(WPADDevConfig));
    memset(&p->extConfig, 0, sizeof(WPADExtConfig));
    memset(&p->encryptionKey, 0, sizeof(p->encryptionKey));
    memset(&p->decryptAddTable, 0, sizeof(p->decryptAddTable));
    memset(&p->decryptXorTable, 0, sizeof(p->decryptXorTable));
    memset(&p->gameInfo, 0, sizeof(WPADGameInfo));

    p->UNK_0x38[0] = -1;
    p->UNK_0x38[1] = -1;

    p->stdCmdQueue.buffer = p->stdCmdQueueList;
    p->stdCmdQueue.capacity = ARRAY_SIZE(p->stdCmdQueueList);
    p->extCmdQueue.buffer = p->extCmdQueueList;
    p->extCmdQueue.capacity = ARRAY_SIZE(p->extCmdQueueList);

    WPADiClearQueue(&p->stdCmdQueue);
    WPADiClearQueue(&p->extCmdQueue);

    _extCnt[chan] = 0;

    _wmb[chan].at_0x00 = 0;
    _wmb[chan].at_0x04 = 0;
    _wmb[chan].at_0x08 = 0;
    _wmb[chan].at_0x0c = 0;
    _wmb[chan].at_0x10 = NULL;

    _rumbleCnt[chan] = 0;
}

// TODO(kiwi) _wpd should be 32-byte aligned, but doing so breaks this function
static u8 FAKE_ALIGNMENT[0x10];


void WPADiInitSub(void) {
    BOOL enabled;
    s32 chan;
    int i;

    WPADSetSensorBarPower(TRUE);

    for (i = 0; i < WUD_MAX_DEV_ENTRY; i++) {
        _dev_handle_index[i] = WUD_DEV_HANDLE_INVALID;
    }

    DEBUGPrint("WPADInit()\n");

    for (chan = 0; chan < WPAD_MAX_CONTROLLERS; chan++) {
        _wpdcb[chan] = &_wpd[chan];
        _chan_active_state[chan] = FALSE;

        _wpdcb[chan]->connectCB = NULL;
        __ClearControlBlock(chan);
        OSInitThreadQueue(&_wpd[chan].threadQueue);

        _extCnt[chan] = 0;
        _rumbleCnt[chan] = 0;
    }

    _sleepTime = 5;
    _gamecode = OSGetAppGamename();
    _gametype = OSGetAppType();
    _dpdSensitivity = __GetDpdSensitivity();
    _sensorBarPos = __GetSensorBarPosition();
    _rumble = __GetMotorMode();
    _speakerVolume = __GetSpeakerVolume();
    _senseCnt = 0;
    _checkCnt = 0;
    _afhCnt = 0;
    _shutdown = FALSE;
    _scFlush = FALSE;
    _scSetting = TRUE;
    _afhChannel = -1;

    OSCreateAlarm(&_managerAlarm);
    OSSetPeriodicAlarm(&_managerAlarm, OSGetTime(), OS_MSEC_TO_TICKS(1),
                       WPADiManageHandler0);

    OSRegisterVersion(__WPADVersion);
}

void WPADInit(void) {
    if (!_regShutdown) {
        OSRegisterShutdownFunction(&ShutdownFunctionInfo);
        _regShutdown = TRUE;
    }

    if (WUDInit()) {
        _initialized = FALSE;
        WPADiInitSub();
    }
}

DECOMP_INLINE void __WPADShutdown(void) {
    BOOL enabled = OSDisableInterrupts();
    int i;

    if (_shutdown) {
        OSRestoreInterrupts(enabled);
        return;
    }

    _shutdown = TRUE;

    WUDSetVisibility(FALSE, FALSE);

    for (i = WUD_MAX_DEV_ENTRY_FOR_STD + WPAD_CHAN0;
         i < WUD_MAX_DEV_ENTRY_FOR_STD + WPAD_MAX_CONTROLLERS; i++) {
        memset(&_scArray.devices[i], 0, sizeof(SCBtDeviceInfo));
    }

    OSCancelAlarm(&_managerAlarm);

    WUDSetHidRecvCallback(NULL);
    WUDShutdown();

    OSRestoreInterrupts(enabled);
}

void __WPADReconnect(void) {
    BOOL enabled = OSDisableInterrupts();
    int i;

    if (_shutdown) {
        OSRestoreInterrupts(enabled);
        return;
    }

    _shutdown = TRUE;

    BTA_DmSendHciReset();

    OSCancelAlarm(&_managerAlarm);

    WUDSetHidRecvCallback(NULL);
    WUDShutdown();

    OSRestoreInterrupts(enabled);
}

BOOL WPADStartSimpleSync(void) {
    return WUDStartSyncSimple();
}

BOOL WPADStartFastSimpleSync(void) {
    return WUDStartFastSyncSimple();
}

BOOL WPADStopSimpleSync(void) {
    return WUDStopSyncSimple();
}

BOOL WPADStartClearDevice(void) {
    return WUDStartClearDevice();
}

WPADSyncDeviceCallback
WPADSetSimpleSyncCallback(WPADSyncDeviceCallback pCallback) {
    return WUDSetSyncDeviceCallback(pCallback);
}

WPADClearDeviceCallback
WPADSetClearDeviceCallback(WPADClearDeviceCallback pCallback) {
    return WUDSetClearDeviceCallback(pCallback);
}

void WPADRegisterAllocator(WPADAllocFunc pAllocFunc, WPADFreeFunc pFreeFunc) {
    WUDRegisterAllocator(pAllocFunc, pFreeFunc);
}

u32 WPADGetWorkMemorySize(void) {
    return WUDGetAllocatedMemSize();
}

WPADLibStatus WPADGetStatus(void) {
    return (WPADLibStatus)WUDGetStatus();
}

void WPADGetAddress(s32 chan, BD_ADDR_PTR pAddr) {
    WPADCB* p = _wpdcb[chan];
    BD_ADDR_PTR pDevAddr;
    BOOL enabled;
    s8 devHandle;

    enabled = OSDisableInterrupts();
    devHandle = p->devHandle;
    OSRestoreInterrupts(enabled);

    pDevAddr = _WUDGetDevAddr(devHandle);

    if (pDevAddr != NULL)
        WUD_BDCPY(pAddr, pDevAddr);
    else {
        memset(pAddr, 0, BD_ADDR_LEN);
    }
}

u8 WPADGetSensorBarPosition(void) {
    BOOL enabled = OSDisableInterrupts();
    u8 pos = _sensorBarPos;
    OSRestoreInterrupts(enabled);
    return pos;
}

static void setupCallback(s32 chan, s32 status) {
    WPADCB* p = _wpdcb[chan];

    if (status == WPAD_ERR_NO_CONTROLLER) {
        return;
    }

    if (status == WPAD_ERR_OK) {
        p->handshakeFinished = TRUE;

        if (p->connectCB != NULL) {
            p->connectCB(chan, status);
        }
    } else {
        WPADiDisconnect(chan, FALSE);
    }
}

static void abortConnCallback(s32 chan, s32 status) {
    WPADCB* p = _wpdcb[chan];

    if (status != WPAD_ERR_OK) {
        WPADiClearQueue(&p->stdCmdQueue);

        if (status != WPAD_ERR_NO_CONTROLLER) {
            WPADiDisconnect(chan, FALSE);
        }
    }
}

static void firmwareCheckCallback(s32 chan, s32 status) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    u32 address;
    u16 size;
    u8 port;

    if (status == WPAD_ERR_NO_CONTROLLER) {
        return;
    }

    enabled = OSDisableInterrupts();

    p->configIndex = status == WPAD_ERR_OK ? 1 : 0;
    p->status = WPAD_ERR_OK;

    OSRestoreInterrupts(enabled);

    size = status == WPAD_ERR_OK ? 20 : 42;
    address =
        status == WPAD_ERR_OK ? WM_ADDR_MEM_176C : WM_ADDR_MEM_DEV_CONFIG_0;

    DEBUGPrint(" ==>this error means that the firmware is for NDEV %s\n",
               p->configIndex != 0 ? "2.0" : "2.1 or later");

    WPADiSendSetReportType(&p->stdCmdQueue, WPAD_FMT_CORE_BTN,
                           &abortConnCallback);

    WPADiSendDPDCSB(&p->stdCmdQueue, FALSE, &abortConnCallback);
    WPADiSendSetPort(&p->stdCmdQueue, 1 << chan, &abortConnCallback);

    WPADiSendReadData(&p->stdCmdQueue, p->wmReadDataBuf, sizeof(WPADGameInfo),
                      WM_ADDR_MEM_GAME_INFO_0, &abortConnCallback);
    WPADiSendReadData(&p->stdCmdQueue, p->wmReadDataBuf, sizeof(WPADGameInfo),
                      WM_ADDR_MEM_GAME_INFO_1, &abortConnCallback);

    WPADiSendReadData(&p->stdCmdQueue, p->wmReadDataBuf, size, address,
                      &setupCallback);

    WPADiSendGetContStat(&p->stdCmdQueue, NULL, NULL);
}

static s32 WPADiRetrieveChannel(u8 devHandle) {
    BD_ADDR_PTR pAddr;
    int i;

    pAddr = _WUDGetDevAddr(devHandle);

    for (i = 0; (s16)i < WPAD_MAX_CONTROLLERS; i++) {
        if (WUD_BDCMP(_scArray.active[(u32)i].addr, pAddr) != 0) {
            continue;
        }

        if (_chan_active_state[i]) {
            continue;
        }

        _chan_active_state[i] = TRUE;
        return i;
    }

    for (i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        if (_chan_active_state[i]) {
            continue;
        }

        _chan_active_state[i] = TRUE;
        WUD_BDCPY(&_scArray.regist[WUD_MAX_DEV_ENTRY_FOR_STD + i].addr, pAddr);
        _scFlush = TRUE;

        return i;
    }

    return WPAD_CHAN_INVALID;
}

static void WPADiConnCallback(UINT8 devHandle, u8 open) {
    s32 chan;
    WPADCB* p;
    WPADCommand command;
    BOOL remain;

    if (open) {
        DEBUGPrint("connection is opened\n");

        chan = WPADiRetrieveChannel(devHandle);

        p = _wpdcb[chan];
        _dev_handle_index[devHandle] = chan;

        __ClearControlBlock(chan);
        p->devHandle = devHandle;

        p->devType = WPAD_DEV_CORE;
        p->dataFormat = WPAD_FMT_CORE_BTN;
        p->used = TRUE;
        p->status = WPAD_ERR_OK;
        p->radioSensitivity = 100;
        p->sleeping = FALSE;

        WPADiSendReadData(&p->stdCmdQueue, p->wmReadDataBuf, 1,
                          WM_ADDR_MEM_1770, firmwareCheckCallback);

        __SetScreenSaverFlag(TRUE);
    } else {
        DEBUGPrint("connection is closed\n");

        chan = _dev_handle_index[devHandle];
        _dev_handle_index[devHandle] = WUD_DEV_HANDLE_INVALID;

        if (chan != WUD_DEV_HANDLE_INVALID) {
            p = _wpdcb[chan];
            p->status = WPAD_ERR_NO_CONTROLLER;

            if (p->cmdBlkCB != NULL) {
                p->cmdBlkCB(chan, WPAD_ERR_NO_CONTROLLER);
            } else if (_wmb[chan].at_0x10 != NULL) {
                _wmb[chan].at_0x10(chan, WPAD_ERR_NO_CONTROLLER);
            }

            do {
                remain = WPADiGetCommand(&p->stdCmdQueue, &command);

                if (remain) {
                    if (command.cmdCB != NULL) {
                        command.cmdCB(chan, WPAD_ERR_NO_CONTROLLER);
                    }

                    WPADiPopCommand(&p->stdCmdQueue);
                }
            } while (remain);

            DEBUGPrint("clean up command queue\n");

            if (p->samplingBuf != NULL) {
                WPADSetAutoSamplingBuf(chan, p->samplingBuf,
                                       p->samplingBufSize);
            }

            __ClearControlBlock(chan);
            _chan_active_state[chan] = FALSE;

            if (p->connectCB != NULL) {
                p->connectCB(chan, WPAD_ERR_NO_CONTROLLER);
            }
        } else {
            DEBUGPrint("WARNING: disconnection for device handle not assigned "
                       "to channel.\n");
        }
    }
}

static void WPADiRecvCallback(UINT8 devHandle, UINT8* pReport, UINT16 len) {
    s32 result;
    u8 port = _dev_handle_index[devHandle];

    // @bug Accepts WPAD_MAX_CONTROLLERS
    if (port <= WPAD_MAX_CONTROLLERS) {
        result = WPADiHIDParser(port, pReport);

        if (result != 0) {
            DEBUGPrint("HID Parser reports: %d\n", result);
        }
    } else {
        DEBUGPrint("WPADiRecvCallback(): Unknown channel %d\n", port);
    }
}

static s32 WPADiGetStatus(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    s32 status = p->status;

    OSRestoreInterrupts(enabled);
    return status;
}

void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAccGravityUnit* pAcc) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    if (pAcc != NULL) {
        switch (type) {
        case WPAD_ACC_GRAVITY_UNIT_CORE: {
            pAcc->x = p->devConfig.accX1g - p->devConfig.accX0g;
            pAcc->y = p->devConfig.accY1g - p->devConfig.accY0g;
            pAcc->z = p->devConfig.accZ1g - p->devConfig.accZ0g;
            break;
        }

        case WPAD_ACC_GRAVITY_UNIT_FS: {
            pAcc->x = p->extConfig.u.fs.accX1g - p->extConfig.u.fs.accX0g;
            pAcc->y = p->extConfig.u.fs.accY1g - p->extConfig.u.fs.accY0g;
            pAcc->z = p->extConfig.u.fs.accZ1g - p->extConfig.u.fs.accZ0g;
            break;
        }
        }
    }

    OSRestoreInterrupts(enabled);
}

static void DisconnectCallback(s32 chan, s32 status) {
    WPADCB* p = _wpdcb[chan];

    if (status != WPAD_ERR_NO_CONTROLLER) {
        BTA_HhClose(p->devHandle);
    }
}

static void WPADiDisconnect(s32 chan, BOOL sleep) {
    WPADCB* p = _wpdcb[chan];
    s32 status;
    BOOL enabled;

    status = WPADiGetStatus(chan);
    if (status == WPAD_ERR_NO_CONTROLLER) {
        return;
    }

    if (sleep) {
        enabled = OSDisableInterrupts();

        if (p->sleeping) {
            OSRestoreInterrupts(enabled);
            return;
        }

        p->sleeping = TRUE;

        OSRestoreInterrupts(enabled);
        WPADControlLed(chan, 0, DisconnectCallback);
    } else {
        BD_ADDR addr;
        WPADGetAddress(chan, addr);

        btm_remove_acl(addr);
    }
}

void WPADDisconnect(s32 chan) {
    s32 status;

    memset(&_scArray.devices[WUD_MAX_DEV_ENTRY_FOR_STD + chan], 0,
           sizeof(SCBtDeviceInfo));

    _scFlush = TRUE;

    WPADiDisconnect(chan, TRUE);
}

s32 WPADProbe(s32 chan, s32* pDevType) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    s32 status;

    enabled = OSDisableInterrupts();

    if (pDevType != NULL) {
        *pDevType = p->devType;
    }

    status = p->status;

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (p->devType == WPAD_DEV_NOT_FOUND) {
            status = WPAD_ERR_NO_CONTROLLER;
        } else if (!p->handshakeFinished) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        }
    }

    OSRestoreInterrupts(enabled);
    return status;
}

WPADSamplingCallback WPADSetSamplingCallback(s32 chan,
                                             WPADSamplingCallback pCallback) {

    WPADCB* p;
    BOOL enabled;
    WPADSamplingCallback pOldCallback;

    DEBUGPrint("WPADSetSamplingCallback()\n");

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];

    pOldCallback = p->samplingCB;
    p->samplingCB = pCallback;

    OSRestoreInterrupts(enabled);
    return pOldCallback;
}

WPADConnectCallback WPADSetConnectCallback(s32 chan,
                                           WPADConnectCallback pCallback) {

    WPADCB* p;
    BOOL enabled;
    WPADConnectCallback pOldCallback;

    DEBUGPrint("WPADSetConnectCallback()\n");

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];

    pOldCallback = p->connectCB;
    p->connectCB = pCallback;

    OSRestoreInterrupts(enabled);
    return pOldCallback;
}

WPADExtensionCallback
WPADSetExtensionCallback(s32 chan, WPADExtensionCallback pCallback) {

    WPADCB* p;
    BOOL enabled;
    WPADExtensionCallback pOldCallback;

    DEBUGPrint("WPADSetExtensionCallback()\n");

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];

    pOldCallback = p->extensionCB;
    p->extensionCB = pCallback;

    OSRestoreInterrupts(enabled);
    return pOldCallback;
}

u32 WPADGetDataFormat(s32 chan) {
    BOOL enabled = OSDisableInterrupts();
    WPADCB* p = _wpdcb[chan];

    u32 format = p->dataFormat;

    OSRestoreInterrupts(enabled);
    return format;
}

s32 WPADSetDataFormat(s32 chan, u32 format) {
    WPADCB* p = _wpdcb[chan];
    s32 status;
    BOOL enabled;
    BOOL handshake;
    u32 currFormat;

    enabled = OSDisableInterrupts();

    handshake = p->handshakeFinished;
    status = p->status;
    currFormat = p->dataFormat;

    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        goto _end;
    }

    if (!handshake) {
        status = WPAD_ERR_COMMUNICATION_ERROR;
        goto _end;
    }

    if (currFormat != format) {
        if (!WPADiSendSetReportType(&p->stdCmdQueue, format, NULL)) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        } else {
            enabled = OSDisableInterrupts();
            p->dataFormat = format;
            OSRestoreInterrupts(enabled);

            status = WPAD_ERR_OK;
        }
    } else {
        status = WPAD_ERR_OK;
    }

_end:
    return status;
}

static void __infoCallback(s32 chan, s32 result) {
    WPADCB* p = _wpdcb[chan];

    if (p->getInfoCB != NULL) {
        p->getInfoCB(chan, result);
    }

    p->getInfoCB = NULL;
    p->getInfoBusy = FALSE;
}

s32 WPADGetInfoAsync(s32 chan, WPADInfo* pInfo, WPADCallback pCallback) {
    BOOL handshake;
    s32 status;
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    u8 getInfoBusy;

    enabled = OSDisableInterrupts();

    handshake = p->handshakeFinished;
    status = p->status;
    getInfoBusy = p->getInfoBusy;

    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        goto _end;
    }

    if (!handshake || getInfoBusy) {
        status = WPAD_ERR_COMMUNICATION_ERROR;
        goto _end;
    }

    enabled = OSDisableInterrupts();

    p->getInfoBusy = TRUE;
    p->getInfoCB = pCallback;

    OSRestoreInterrupts(enabled);

    if (WPADiSendGetContStat(&p->stdCmdQueue, pInfo, __infoCallback)) {
        status = WPAD_ERR_OK;
        goto _end;
    }

    status = WPAD_ERR_COMMUNICATION_ERROR;

    enabled = OSDisableInterrupts();

    p->getInfoBusy = FALSE;
    p->getInfoCB = NULL;

    OSRestoreInterrupts(enabled);

_end:
    if (status != WPAD_ERR_OK && pCallback != NULL) {
        pCallback(chan, status);
    }

    return status;
}

void WPADControlMotor(s32 chan, u32 command) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();
    s32 status = p->status;

    if (status == WPAD_ERR_NO_CONTROLLER) {
        OSRestoreInterrupts(enabled);
        return;
    }

    if (!_rumble && (command != WPAD_MOTOR_STOP || p->motorRunning != TRUE)) {
        OSRestoreInterrupts(enabled);
        return;
    }

    if (command == WPAD_MOTOR_STOP && p->motorRunning == FALSE ||
        command == WPAD_MOTOR_RUMBLE && p->motorRunning == TRUE) {
        OSRestoreInterrupts(enabled);
        return;
    }

    p->motorRunning = command == WPAD_MOTOR_STOP ? FALSE : TRUE;
    p->motorBusy = TRUE;

    OSRestoreInterrupts(enabled);
}

void WPADEnableMotor(BOOL enable) {
    BOOL enabled = OSDisableInterrupts();
    _rumble = enable;
    OSRestoreInterrupts(enabled);
}

BOOL WPADIsMotorEnabled(void) {
    BOOL enabled = OSDisableInterrupts();
    BOOL motorEnabled = _rumble;
    OSRestoreInterrupts(enabled);

    return motorEnabled;
}

s32 WPADControlLed(s32 chan, u8 flags, WPADCallback pCallback) {
    WPADCB* p = _wpdcb[chan];
    BOOL success;
    BOOL enabled;
    BOOL handshake;
    s32 status;

    status = WPAD_ERR_OK;

    enabled = OSDisableInterrupts();
    status = p->status;
    handshake = p->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshake) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        } else {
            success = WPADiSendSetPort(&p->stdCmdQueue, flags, pCallback);
            status = success ? 0 : WPAD_ERR_COMMUNICATION_ERROR;
        }
    }

    if (status != WPAD_ERR_OK && pCallback != NULL) {
        pCallback(chan, status);
    }

    return status;
}

BOOL WPADSaveConfig(WPADSaveCallback pCallback) {
    BOOL success = TRUE;
    BOOL enabled;
    u8 volume;
    u8 mode;

    if (SCCheckStatus() != SC_STATUS_OK) {
        return FALSE;
    }

    enabled = OSDisableInterrupts();
    volume = _speakerVolume;
    mode = _rumble ? SC_MOTOR_ON : SC_MOTOR_OFF;
    OSRestoreInterrupts(enabled);

    success &= SCSetWpadSpeakerVolume(volume);
    success &= SCSetWpadMotorMode(mode);

    if (success) {
        SCFlushAsync(pCallback);
    } else if (pCallback != NULL) {
        pCallback(SC_STATUS_FATAL);
    }

    return success;
}

void WPADRead(s32 chan, WPADStatus* pStatus) {
    BOOL enabled = OSDisableInterrupts();
    WPADCB* p = _wpdcb[chan];

    u8 rxBufIndex = p->rxBufIndex != 0 ? 0 : 1;
    WPADStatus* pRxStatus = (WPADStatus*)p->rxBufs[rxBufIndex];

    switch (pRxStatus->err) {
    case WPAD_ERR_OK: {
        if (p->dataFormat == WPAD_FMT_CORE_BTN ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC_DPD) {

            memcpy(pStatus, pRxStatus, sizeof(WPADStatus));

        } else if (p->dataFormat == WPAD_FMT_FS_BTN ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) {

            memcpy(pStatus, pRxStatus, sizeof(WPADFSStatus));

        } else if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {

            memcpy(pStatus, pRxStatus, sizeof(WPADCLStatus));

        } else {
            memcpy(pStatus, pRxStatus, sizeof(WPADStatusEx));
        }

        break;
    }

    case WPAD_ERR_COMMUNICATION_ERROR:
    case WPAD_ERR_CORRUPTED: {
        memcpy(pStatus, pRxStatus, sizeof(WPADStatus));
        break;
    }

    default: {
        if (p->dataFormat == WPAD_FMT_CORE_BTN ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC_DPD) {

            memset(pStatus, 0, sizeof(WPADStatus));

        } else if (p->dataFormat == WPAD_FMT_FS_BTN ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) {

            memset(pStatus, 0, sizeof(WPADFSStatus));

        } else if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {

            memset(pStatus, 0, sizeof(WPADCLStatus));

        } else {
            memset(pStatus, 0, sizeof(WPADStatusEx));
        }

        pStatus->err = pRxStatus->err;
        break;
    }
    }

    OSRestoreInterrupts(enabled);
}

void WPADSetAutoSamplingBuf(s32 chan, void* pBuffer, u32 len) {
    WPADCB* p;
    BOOL enabled;
    s8 defaultErr;
    s32 fmtSize;
    int i;

    DEBUGPrint("WPADSetAutoSamplingBuf()\n");

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];

    defaultErr = p->status == WPAD_ERR_NO_CONTROLLER ? WPAD_ERR_NO_CONTROLLER
                                                     : WPAD_ERR_INVALID;

    if (p->dataFormat == WPAD_FMT_CORE_BTN ||
        p->dataFormat == WPAD_FMT_CORE_BTN_ACC ||
        p->dataFormat == WPAD_FMT_CORE_BTN_ACC_DPD) {

        fmtSize = sizeof(WPADStatus);

    } else if (p->dataFormat == WPAD_FMT_FS_BTN ||
               p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
               p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) {

        fmtSize = sizeof(WPADFSStatus);

    } else if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
               p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
               p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {

        fmtSize = sizeof(WPADCLStatus);

    } else {
        fmtSize = sizeof(WPADStatusEx);
    }

    if (pBuffer != NULL) {
        memset(pBuffer, 0, fmtSize * len);

        for (i = 0; i < len; i++) {
            ((WPADStatus*)((u8*)pBuffer + i * fmtSize))->err = defaultErr;
        }

        p->samplingBufIndex = -1;
        p->samplingBufSize = len;
    }

    p->samplingBuf = pBuffer;

    OSRestoreInterrupts(enabled);
}

void WPADiExcludeButton(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    u8 rxBufIndex = p->rxBufIndex != 0 ? 0 : 1;
    void* pRxBuffer = p->rxBufs[rxBufIndex];

    WPADStatus* pStatus;
    WPADCLStatus* pStatusCL;

    pStatus = (WPADStatus*)pRxBuffer;

    if ((pStatus->button & (WPAD_BUTTON_LEFT | WPAD_BUTTON_RIGHT)) ==
        (WPAD_BUTTON_LEFT | WPAD_BUTTON_RIGHT)) {

        pStatus->button &= ~WPAD_BUTTON_RIGHT;
    }

    if ((pStatus->button & (WPAD_BUTTON_UP | WPAD_BUTTON_DOWN)) ==
        (WPAD_BUTTON_UP | WPAD_BUTTON_DOWN)) {

        pStatus->button &= ~WPAD_BUTTON_DOWN;
    }

    if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
        p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
        p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {
        pStatusCL = (WPADCLStatus*)pRxBuffer;

        if ((pStatusCL->clButton &
             (WPAD_BUTTON_CL_LEFT | WPAD_BUTTON_CL_RIGHT)) ==
            (WPAD_BUTTON_CL_LEFT | WPAD_BUTTON_CL_RIGHT)) {

            pStatusCL->clButton &= ~WPAD_BUTTON_CL_RIGHT;
        }

        if ((pStatusCL->clButton & (WPAD_BUTTON_CL_UP | WPAD_BUTTON_CL_DOWN)) ==
            (WPAD_BUTTON_CL_UP | WPAD_BUTTON_CL_DOWN)) {

            pStatusCL->clButton &= ~WPAD_BUTTON_CL_DOWN;
        }
    }

    OSRestoreInterrupts(enabled);
}

void WPADiCopyOut(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    u8 rxBufIndex = p->rxBufIndex != 0 ? 0 : 1;
    WPADStatus* pStatus = (WPADStatus*)p->rxBufs[rxBufIndex];

    if (p->samplingBuf != NULL) {
        if (++p->samplingBufIndex >= p->samplingBufSize) {
            p->samplingBufIndex = 0;
        }

        if (p->dataFormat == WPAD_FMT_CORE_BTN ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC ||
            p->dataFormat == WPAD_FMT_CORE_BTN_ACC_DPD) {

            memcpy(&p->samplingBuf[p->samplingBufIndex], pStatus,
                   sizeof(WPADStatus));

        } else if (p->dataFormat == WPAD_FMT_FS_BTN ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_FS_BTN_ACC_DPD) {

            memcpy(&p->samplingBufFS[p->samplingBufIndex], pStatus,
                   !pStatus->err ? sizeof(WPADFSStatus) : sizeof(WPADStatus));

        } else if (p->dataFormat == WPAD_FMT_CLASSIC_BTN ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC ||
                   p->dataFormat == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {

            memcpy(&p->samplingBufCL[p->samplingBufIndex], pStatus,
                   !pStatus->err ? sizeof(WPADCLStatus) : sizeof(WPADStatus));

        } else {
            memcpy(&p->samplingBufEx[p->samplingBufIndex], pStatus,
                   !pStatus->err ? sizeof(WPADStatusEx) : sizeof(WPADStatus));
        }
    }

    if (p->samplingCB != NULL) {
        p->samplingCB(chan);
    }

    p->copyOutCount++;
    OSRestoreInterrupts(enabled);
}

BOOL WPADIsSpeakerEnabled(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    BOOL spkEnabled = p->wpInfo.speaker;

    OSRestoreInterrupts(enabled);
    return spkEnabled;
}

s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback pCallback) {
    WPADCB* p;
    BOOL enabled;
    BOOL spkEnable;
    BOOL handshake;
    s32 status;

    // clang-format off
    u8 config[SPK_CONFIG_SIZE] = {0x00,
                                  0x00,                            // 4-bit ADPCM
                                  0xD0, 0x07,                      // 3000Hz (little-endian)
                                  WPAD_MAX_SPEAKER_VOLUME / 2 + 1, // Default volume
                                  0x0C, 0x0E                       // ???
    };
    // clang-format on

    p = _wpdcb[chan];

    enabled = OSDisableInterrupts();

    spkEnable = p->wpInfo.speaker;
    status = p->status;
    handshake = p->handshakeFinished;

    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        goto _end;
    }

    if (!handshake) {
        status = WPAD_ERR_COMMUNICATION_ERROR;
        goto _end;
    }

    if (command == WPAD_SPEAKER_OFF) {
        if (!spkEnable) {
            status = WPAD_ERR_OK;
        } else {
            enabled = OSDisableInterrupts();

            if (__CanPushCmdQueue(&p->stdCmdQueue, 5)) {
                WPADiSendMuteSpeaker(&p->stdCmdQueue, TRUE, NULL);

                WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x01, WM_REG_SPEAKER_01,
                                      NULL);
                WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x00, WM_REG_SPEAKER_09,
                                      NULL);

                WPADiSendEnableSpeaker(&p->stdCmdQueue, FALSE, NULL);

                WPADiSendGetContStat(&p->stdCmdQueue, NULL, pCallback);

                OSRestoreInterrupts(enabled);
                return WPAD_ERR_OK;
            }

            status = WPAD_ERR_COMMUNICATION_ERROR;
            OSRestoreInterrupts(enabled);
        }
    } else {
        switch (command) {
        case WPAD_SPEAKER_ON:
        case WPAD_SPEAKER_5: {
            enabled = OSDisableInterrupts();

            if (__CanPushCmdQueue(&p->stdCmdQueue, 7)) {
                WPADiSendEnableSpeaker(&p->stdCmdQueue, TRUE, NULL);
                WPADiSendMuteSpeaker(&p->stdCmdQueue, TRUE, NULL);

                WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x01, WM_REG_SPEAKER_09,
                                      NULL);
                // Sends 0x80 instead of 0x08?
                WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x80, WM_REG_SPEAKER_01,
                                      NULL);

                config[4] = _speakerVolume;

                WPADiSendWriteData(&p->stdCmdQueue, &config, SPK_CONFIG_SIZE,
                                   WM_REG_SPEAKER_01, NULL);

                WPADiSendMuteSpeaker(&p->stdCmdQueue, FALSE, NULL);

                WPADiSendGetContStat(&p->stdCmdQueue, NULL, pCallback);

                OSRestoreInterrupts(enabled);
                return WPAD_ERR_OK;
            }

            status = WPAD_ERR_COMMUNICATION_ERROR;

            OSRestoreInterrupts(enabled);
            break;
        }

        case WPAD_SPEAKER_MUTE: {
            if (!WPADiSendMuteSpeaker(&p->stdCmdQueue, TRUE, pCallback)) {
                status = WPAD_ERR_COMMUNICATION_ERROR;
                break;
            }

            return WPAD_ERR_OK;
        }

        case WPAD_SPEAKER_UNMUTE: {
            if (!WPADiSendMuteSpeaker(&p->stdCmdQueue, FALSE, pCallback)) {
                status = WPAD_ERR_COMMUNICATION_ERROR;
                break;
            }

            return WPAD_ERR_OK;
        }

        case WPAD_SPEAKER_PLAY: {
            if (!WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x01, WM_REG_SPEAKER_08,
                                       pCallback)) {

                status = WPAD_ERR_COMMUNICATION_ERROR;
                break;
            }

            return WPAD_ERR_OK;
        }
        }
    }

_end:
    if (pCallback != NULL) {
        pCallback(chan, status);
    }

    return status;
}

u8 WPADGetSpeakerVolume(void) {
    BOOL enabled = OSDisableInterrupts();
    u8 volume = _speakerVolume;
    OSRestoreInterrupts(enabled);
    return volume;
}

void WPADSetSpeakerVolume(u8 volume) {
    BOOL enabled = OSDisableInterrupts();
    _speakerVolume = __ClampSpeakerVolume(volume);
    OSRestoreInterrupts(enabled);
}

static BOOL IsBusyStream(s32 chan) {
    BOOL enabled;
    WPADCB* p = _wpdcb[chan];
    u8 radioQuality;
    u32 devType;

    u8 bufferStatus;
    u16 bteBufferStatus;
    u16 btmBufferStatus;

    u8 audioFrames;
    s8 queueSize;
    u8 linkNumber;

    enabled = OSDisableInterrupts();

    radioQuality = p->radioQuality;
    devType = p->devType;
    bufferStatus = WUDGetBufferStatus();

    queueSize = __GetCmdNumber(&p->stdCmdQueue);

    bteBufferStatus = _WPADGetStackBufferStatus(chan);
    btmBufferStatus = _WPADGetModuleBufferStatus(chan);
    audioFrames = p->audioFrames;

    linkNumber = _WUDGetLinkNumber();

    OSRestoreInterrupts(enabled);

    if (radioQuality != WPAD_RADIO_QUALITY_GOOD || btmBufferStatus > 3 ||
        bufferStatus == 10 || bufferStatus >= linkNumber * 2 + 2 ||
        devType == WPAD_DEV_UNKNOWN || queueSize >= 21 || audioFrames >= 1) {

        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL WPADCanSendStreamData(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    BOOL handshake;
    s32 status;

    enabled = OSDisableInterrupts();
    status = p->status;
    handshake = p->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER || !handshake || IsBusyStream(chan)) {

        return FALSE;
    } else {
        return TRUE;
    }
}

s32 WPADSendStreamData(s32 chan, void* pData, u16 len) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    BOOL handshake;
    s32 status;

    enabled = OSDisableInterrupts();
    status = p->status;
    handshake = p->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        return WPAD_ERR_NO_CONTROLLER;
    }

    if (!handshake) {
        return WPAD_ERR_COMMUNICATION_ERROR;
    }

    if (IsBusyStream(chan)) {
        return WPAD_ERR_COMMUNICATION_ERROR;
    }

    if (!WPADiSendStreamData(&p->stdCmdQueue, pData, len)) {
        return WPAD_ERR_COMMUNICATION_ERROR;
    }

    enabled = OSDisableInterrupts();
    p->audioFrames++;
    OSRestoreInterrupts(enabled);

    return WPAD_ERR_OK;
}

u8 WPADGetDpdSensitivity(void) {
    return _dpdSensitivity;
}

BOOL WPADSetSensorBarPower(BOOL enable) {
    u32 oldReg;
    u32 newReg;
    BOOL enabled;
    BOOL old;

    enabled = OSDisableInterrupts();
    oldReg = ACRReadReg(ACR_GPIO1BOUT);

    if (enable) {
        newReg = oldReg | GPIO_SENSORBAR;
    } else {
        newReg = oldReg & ~GPIO_SENSORBAR;
    }

    ACRWriteReg(ACR_GPIO1BOUT, newReg);
    old = oldReg & GPIO_SENSORBAR ? TRUE : FALSE;

    OSRestoreInterrupts(enabled);
    return old;
}

BOOL WPADIsDpdEnabled(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled = OSDisableInterrupts();

    BOOL dpdEnabled = p->wpInfo.dpd;

    OSRestoreInterrupts(enabled);
    return dpdEnabled;
}

static void __dpdCb(s32 chan, s32 result) {
    WPADCB* p = _wpdcb[chan];

    p->currentDpdCommand = p->pendingDpdCommand;
    p->wpInfo.dpd = p->pendingDpdCommand == WPAD_DPD_DISABLE ? 0 : 1;
}

s32 WPADControlDpd(s32 chan, u32 command, WPADCallback pCallback) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    BOOL dpdEnabled;
    BOOL handshake;
    u8 currCmd;
    u8 pendingCmd;
    s32 status;

    // clang-format off
    static const u8 cfg1[WPAD_MAX_DPD_SENS][DPD_CONFIG1_SIZE] = {
        {0x02, 0x00, 0x00, 0x71, 0x01, 0x00, 0x64, 0x00, 254},
        {0x02, 0x00, 0x00, 0x71, 0x01, 0x00, 0x96, 0x00, 180},
        {0x02, 0x00, 0x00, 0x71, 0x01, 0x00, 0xAA, 0x00, 100},
        {0x02, 0x00, 0x00, 0x71, 0x01, 0x00, 0xC8, 0x00,  54},
        {0x07, 0x00, 0x00, 0x71, 0x01, 0x00, 0x72, 0x00,  32}
    };
    // clang-format on

    // clang-format off
    static const u8 cfg2[WPAD_MAX_DPD_SENS][DPD_CONFIG2_SIZE] = {
        {0xFD, 0x05},
        {0xB3, 0x04},
        {0x63, 0x03},
        {0x35, 0x03},
        {0x1F, 0x03}
    };
    // clang-format on

    enabled = OSDisableInterrupts();

    dpdEnabled = p->wpInfo.dpd;
    currCmd = p->currentDpdCommand;
    pendingCmd = p->pendingDpdCommand;
    status = p->status;
    handshake = p->handshakeFinished;

    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        goto _end;
    }

    if (!handshake) {
        status = WPAD_ERR_COMMUNICATION_ERROR;
        goto _end;
    }

    if (command == WPAD_DPD_DISABLE) {
        if (!dpdEnabled) {
            status = WPAD_ERR_OK;
        } else {
            enabled = OSDisableInterrupts();

            if (__CanPushCmdQueue(&p->stdCmdQueue, 3)) {
                p->pendingDpdCommand = command;

                WPADiSendEnableDPD(&p->stdCmdQueue, FALSE, NULL);
                WPADiSendDPDCSB(&p->stdCmdQueue, FALSE, &__dpdCb);

                WPADiSendGetContStat(&p->stdCmdQueue, NULL, pCallback);

                OSRestoreInterrupts(enabled);
                return WPAD_ERR_OK;
            }

            status = WPAD_ERR_COMMUNICATION_ERROR;

            OSRestoreInterrupts(enabled);
        }
    } else if (command != pendingCmd) {
        enabled = OSDisableInterrupts();

        if (__CanPushCmdQueue(&p->stdCmdQueue, 8)) {
            p->pendingDpdCommand = command;

            WPADiSendEnableDPD(&p->stdCmdQueue, TRUE, NULL);
            WPADiSendDPDCSB(&p->stdCmdQueue, TRUE, NULL);

            WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x01, WM_REG_DPD_30, NULL);

            WPADiSendWriteData(&p->stdCmdQueue, cfg1[_dpdSensitivity - 1],
                               DPD_CONFIG1_SIZE, WM_REG_DPD_CONFIG_BLOCK_1,
                               NULL);

            WPADiSendWriteData(&p->stdCmdQueue, cfg2[_dpdSensitivity - 1],
                               DPD_CONFIG2_SIZE, WM_REG_DPD_CONFIG_BLOCK_2,
                               NULL);

            WPADiSendWriteDataCmd(&p->stdCmdQueue, command,
                                  WM_REG_DPD_DATA_FORMAT, NULL);
            WPADiSendWriteDataCmd(&p->stdCmdQueue, 0x08, WM_REG_DPD_30,
                                  &__dpdCb);

            WPADiSendGetContStat(&p->stdCmdQueue, NULL, pCallback);

            OSRestoreInterrupts(enabled);
            return WPAD_ERR_OK;
        }

        status = WPAD_ERR_COMMUNICATION_ERROR;

        OSRestoreInterrupts(enabled);
    }

_end:
    if (pCallback != NULL) {
        pCallback(chan, status);
    }

    return status;
}

static void __SendData(s32 chan, WPADCommand command) {
    BOOL enabled;
    BOOL rumble;
    s8 devHandle;
    WPADCB* p;
    UINT8 reportID;
    BT_HDR* pBuffer;
    u8* pRptData;
    s32 status;
    u8* pCmdData;
    UINT16 len;

    pBuffer = NULL;

    reportID = command.reportID;
    pCmdData = command.dataBuf;
    len = command.dataLength;

    enabled = OSDisableInterrupts();

    p = _wpdcb[chan];
    status = p->status;
    devHandle = p->devHandle;

    if (devHandle < 0) {
        OSRestoreInterrupts(enabled);
        return;
    }

    p->status = WPAD_ERR_COMMUNICATION_ERROR;
    rumble = p->motorRunning & _rumble;

    OSRestoreInterrupts(enabled);

    if (reportID == RPTID_SET_RUMBLE) {
        BOOL enabled = OSDisableInterrupts();

        p->status = status;

        OSRestoreInterrupts(enabled);
    } else if (reportID == RPTID_SEND_SPEAKER_DATA) {
        BOOL enabled = OSDisableInterrupts();

        p->status = status;
        p->audioFrames--;

        OSRestoreInterrupts(enabled);
    } else {
        enabled = OSDisableInterrupts();

        switch (reportID) {
        case RPTID_WRITE_DATA: {
            break;
        }

        case RPTID_READ_DATA: {
            p->wmReadHadError = 0;
            p->wmReadAddress = command.readAddress;
            p->wmReadLength = command.readLength;
            p->wmReadDataPtr = command.dstBuf;
            break;
        }

        case RPTID_REQUEST_STATUS: {
            p->status = status;
            p->wpInfoOut = command.statusReportOut;
            p->statusReqBusy = TRUE;
            break;
        }

        case 0xFF: { // wat
            u32 time;
            memcpy(&time, command.dataBuf, sizeof(u32));
            p->lastReportSendTime = __OSGetSystemTime() + time;
            p->UNK_0x910 = 1;
            return;
        }

        default: {
            pCmdData[0] |= (1 << RPT_OUT_FLAG_REQUEST_ACK_RPT);
            break;
        }
        }

        p->cmdBlkCB = command.cmdCB;
        p->lastReportID = reportID;
        p->lastReportSendTime = __OSGetSystemTime() + OS_SEC_TO_TICKS(2);
        p->UNK_0x910 = 0;

        OSRestoreInterrupts(enabled);
    }

    DEBUGPrint("handle = %d, repid = %02x\n", devHandle, reportID);

    pBuffer = GKI_getbuf((u8)(len + 18));
    pBuffer->len = (u8)(len + 1);
    pBuffer->offset = 10;

    pRptData = (u8*)(pBuffer) + sizeof(BT_HDR) + pBuffer->offset;
    pRptData[0] = reportID;
    memcpy(&pRptData[1], pCmdData, len);

    if (rumble) {
        pRptData[RPT_OUT_FLAGS] |= (1 << RPT_OUT_FLAG_RUMBLE);
    } else {
        pRptData[RPT_OUT_FLAGS] &= ~(1 << RPT_OUT_FLAG_RUMBLE);
    }

    BTA_HhSendData((UINT8)devHandle, pBuffer);
}

BOOL WPADiSendSetPort(WPADCommandQueue* pQueue, u8 port,
                      WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_SET_PORT;
    command.dataLength = RPT11_SIZE;
    command.dataBuf[RPT11_LED] = port << 4;
    command.cmdCB = pCallback;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendSetReportType(WPADCommandQueue* pQueue, s32 format,
                            WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_SET_DATA_REPORT_MODE;
    command.dataLength = RPT12_SIZE;
    command.dataBuf[RPT12_CONT_REPORT] = 4; // Always continuous reporting
    command.cmdCB = pCallback;

    switch (format) {
    case WPAD_FMT_CORE_BTN: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN;
        break;
    }
    case WPAD_FMT_CORE_BTN_ACC: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC;
        break;
    }

    case WPAD_FMT_CORE_BTN_ACC_DPD: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_DPD12;
        break;
    }

    case WPAD_FMT_FS_BTN: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_EXT8;
        break;
    }

    case WPAD_FMT_FS_BTN_ACC: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_EXT16;
        break;
    }

    case WPAD_FMT_FS_BTN_ACC_DPD: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_DPD10_EXT9;
        break;
    }

    case WPAD_FMT_CLASSIC_BTN: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_EXT8;
        break;
    }

    case WPAD_FMT_CLASSIC_BTN_ACC: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_EXT16;
        break;
    }

    case WPAD_FMT_CLASSIC_BTN_ACC_DPD: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_DPD10_EXT9;
        break;
    }

    case WPAD_FMT_BTN_ACC_DPD_EXTENDED: {
        command.dataBuf[RPT12_DATA_REPORT_MODE] = RPTID_DATA_BTN_ACC_DPD18_1;
        break;
    }
    }

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendEnableDPD(WPADCommandQueue* pQueue, BOOL enable,
                        WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_ENABLE_DPD;
    command.dataLength = RPT13_SIZE;
    command.dataBuf[RPT13_DPD_ENABLE] = enable ? 4 : 0;
    command.cmdCB = pCallback;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendEnableSpeaker(WPADCommandQueue* pQueue, BOOL enable,
                            WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_ENABLE_SPEAKER;
    command.dataLength = RPT14_SIZE;
    command.dataBuf[RPT14_SPEAKER_ENABLE] = enable ? 4 : 0;
    command.cmdCB = pCallback;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendGetContStat(WPADCommandQueue* pQueue, WPADInfo* pInfo,
                          WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_REQUEST_STATUS;
    command.dataLength = RPT15_SIZE;
    command.dataBuf[0] = 0;
    command.cmdCB = pCallback;
    command.statusReportOut = pInfo;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendWriteDataCmd(WPADCommandQueue* pQueue, u8 cmd, u32 addr,
                           WPADCallback pCallback) {

    return WPADiSendWriteData(pQueue, &cmd, sizeof(u8), addr, pCallback);
}

BOOL WPADiSendWriteData(WPADCommandQueue* pQueue, const void* pSrc, u16 len,
                        u32 addr, WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;
    u8 packedLen = len & 31;

    command.reportID = RPTID_WRITE_DATA;
    command.dataLength = RPT16_SIZE;
    command.cmdCB = pCallback;
    memcpy(&command.dataBuf[RPT16_DATA_DST_ADDRESS], &addr, sizeof(u32));
    memcpy(&command.dataBuf[RPT16_DATA_LENGTH], &packedLen, sizeof(u8));
    memcpy(&command.dataBuf[RPT16_DATA], pSrc, len);

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendReadData(WPADCommandQueue* pQueue, void* pDst, u16 len, u32 addr,
                       WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_READ_DATA;
    command.dataLength = RPT17_SIZE;
    command.cmdCB = pCallback;
    memcpy(&command.dataBuf[RPT17_DATA_SRC_ADDRESS], &addr, sizeof(u32));
    memcpy(&command.dataBuf[RPT17_DATA_LENGTH], &len, sizeof(u16));
    command.dstBuf = pDst;
    command.readLength = len;
    command.readAddress = addr;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendStreamData(WPADCommandQueue* pQueue, const void* pData, u16 len) {
    BOOL success;
    WPADCommand command;
    u8 packedLen = len << 3;

    command.reportID = RPTID_SEND_SPEAKER_DATA;
    command.dataLength = sizeof(command.dataBuf);
    command.dataBuf[RPT18_DATA_LENGTH] = packedLen;
    command.cmdCB = NULL;
    memcpy(&command.dataBuf[RPT18_DATA], pData, len);

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendMuteSpeaker(WPADCommandQueue* pQueue, BOOL mute,
                          WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_MUTE_SPEAKER;
    command.dataLength = RPT19_SIZE;
    command.dataBuf[RPT19_SPEAKER_MUTE] = mute ? 4 : 0;
    command.cmdCB = pCallback;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL WPADiSendDPDCSB(WPADCommandQueue* pQueue, BOOL enable,
                     WPADCallback pCallback) {
    BOOL success;
    WPADCommand command;

    command.reportID = RPTID_SEND_DPD_CSB;
    command.dataLength = RPT1A_SIZE;
    command.dataBuf[RPT1A_DPD_CSB] = enable ? 4 : 0;
    command.cmdCB = pCallback;

    success = WPADiPushCommand(pQueue, command);
    return success;
}

BOOL __CanPushCmdQueue(const WPADCommandQueue* pQueue, s8 num) {
    s8 queueSize = __GetCmdNumber(pQueue);

    if ((u32)(queueSize + num) <= pQueue->capacity - 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

s8 __GetCmdNumber(const WPADCommandQueue* pQueue) {
    BOOL enabled;
    s8 remain;

    enabled = OSDisableInterrupts();

    remain = pQueue->back - pQueue->front;
    if (remain < 0) {
        remain += pQueue->capacity;
    }

    OSRestoreInterrupts(enabled);

    return remain;
}

void WPADiClearQueue(WPADCommandQueue* pQueue) {
    BOOL enabled = OSDisableInterrupts();

    pQueue->front = 0;
    pQueue->back = 0;
    memset(pQueue->buffer, 0, pQueue->capacity * sizeof(WPADCommand));

    OSRestoreInterrupts(enabled);
}

BOOL WPADiPushCommand(WPADCommandQueue* pQueue, WPADCommand command) {
    BOOL enabled = OSDisableInterrupts();

    if (pQueue->capacity - 1 == __GetCmdNumber(pQueue)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    // @bug Useless memset
    memset(&pQueue->buffer[pQueue->back], 0, sizeof(WPADCommand));
    memcpy(&pQueue->buffer[pQueue->back], &command, sizeof(WPADCommand));

    pQueue->back = pQueue->back == pQueue->capacity - 1 ? 0 : pQueue->back + 1;

    OSRestoreInterrupts(enabled);

    return TRUE;
}

BOOL WPADiGetCommand(const WPADCommandQueue* pQueue, WPADCommand* pCommand) {
    BOOL enabled = OSDisableInterrupts();

    if (__GetCmdNumber(pQueue) == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    memcpy(pCommand, &pQueue->buffer[pQueue->front], sizeof(WPADCommand));

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL WPADiPopCommand(WPADCommandQueue* pQueue) {
    BOOL enabled = OSDisableInterrupts();

    if (__GetCmdNumber(pQueue) == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    memset(&pQueue->buffer[pQueue->front], 0, sizeof(WPADCommand));

    pQueue->front =
        pQueue->front == pQueue->capacity - 1 ? 0 : pQueue->front + 1;

    OSRestoreInterrupts(enabled);

    return TRUE;
}

static void __SetScreenSaverFlag(BOOL disable) {
    if (disable) {
        __VIResetRFIdle();
    }
}

static u8 __GetDpdSensitivity(void) {
    u32 result = SCGetBtDpdSensibility();

    if (result < WPAD_MIN_DPD_SENS) {
        result = WPAD_MIN_DPD_SENS;
    }

    if (result > WPAD_MAX_DPD_SENS) {
        result = WPAD_MAX_DPD_SENS;
    }

    return result;
}

static u8 __GetSensorBarPosition(void) {
    // SC_SENSOR_BAR_TOP ? WPAD_SENSOR_BAR_TOP : WPAD_SENSOR_BAR_BOTTOM
    return !!(SCGetWpadSensorBarPosition() == 1);
}

static u32 __GetMotorMode(void) {
    // SC_MOTOR_ON ? WPAD_MOTOR_ON : WPAD_MOTOR_OFF
    return !!(SCGetWpadMotorMode() == 1);
}

static u8 __ClampSpeakerVolume(u8 volume) {
    u8 result = volume;

    if (volume <= 0) {
        result = 0;
    }

    if (volume >= WPAD_MAX_SPEAKER_VOLUME) {
        result = WPAD_MAX_SPEAKER_VOLUME;
    }

    return result;
}

static u8 __GetSpeakerVolume(void) {
    u8 volume = SCGetWpadSpeakerVolume();
    return __ClampSpeakerVolume(volume);
}

u16 _WPADGetStackBufferStatus(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    s32 status;
    s8 handle;

    enabled = OSDisableInterrupts();
    status = p->status;
    handle = p->devHandle;
    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        return 0;
    }

    return _WUDGetQueuedSize(handle);
}

u16 _WPADGetModuleBufferStatus(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    s32 status;
    s8 handle;

    enabled = OSDisableInterrupts();
    status = p->status;
    handle = p->devHandle;
    OSRestoreInterrupts(enabled);

    if (status == WPAD_ERR_NO_CONTROLLER) {
        return 0;
    }

    return _WUDGetNotAckedSize(handle);
}

void WPADRecalibrate(s32 chan) {
    WPADCB* p = _wpdcb[chan];
    BOOL enable = OSDisableInterrupts();

    p->calibrated = FALSE;

    OSRestoreInterrupts(enable);
}

WPADSyncDeviceCallback WPADSetSyncDeviceCallback(WPADSyncDeviceCallback pCallback);
WPADSyncDeviceCallback WPADSetSyncDeviceCallback(WPADSyncDeviceCallback pCallback) {
    return WUDSetSyncDeviceCallback(pCallback);
}

u8 WPADGetRadioSensitivity(s32 chan);
u8 WPADGetRadioSensitivity(s32 chan) {
    WPADCB *p = _wpdcb[chan];
    BOOL enabled;
    u8 val;
    enabled = OSDisableInterrupts();
    val = p->radioSensitivity;
    OSRestoreInterrupts(enabled);
    return val;
}

void WPADSetAutoSleepTime(u8 time);
void WPADSetAutoSleepTime(u8 time) {
    BOOL enabled = OSDisableInterrupts();
    _sleepTime = time;
    OSRestoreInterrupts(enabled);
}

void CloseCallback(s32 chan, s32 result);
void CloseCallback(s32 chan, s32 result) {
    WPADCB *p = _wpdcb[chan];
    if (result != WPAD_ERR_NO_CONTROLLER) {
        BTA_HhClose(p->devHandle);
    }
}

