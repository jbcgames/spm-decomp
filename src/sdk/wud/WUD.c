#include <common.h>

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(msec) ((u32)(msec) * (OS_TIMER_CLOCK / 1000))
#define OSSecondsToTicks(sec) ((u32)(sec) * OS_TIMER_CLOCK)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

typedef void *(*WUDAllocFunc)(u32 size);
typedef u8 (*WUDFreeFunc)(void *ptr);
typedef void (*WUDSyncDeviceCallback)(s32 result, s32 num);
typedef void (*WUDClearDeviceCallback)(s32 result);
typedef void (*WUDHidRecvCallback)(u8 devHandle, u8 *pReport, u16 len);
typedef void (*WUDHidConnCallback)(u8 devHandle, u8 isOpen);
struct OSAlarm;
typedef void (*OSAlarmHandler)(struct OSAlarm *alarm, void *context);

typedef struct OSAlarm {
    u8 pad[0x30];
} OSAlarm;

typedef struct WUDDevInfo {
    u8 devName[64];
    u8 devAddr[6];
    u8 linkKey[16];
    u8 devHandle;
    u8 subclass;
    u8 appID;
    u8 status;
    u8 UNK_0x5A;
    u8 UNK_0x5B;
    u8 UNK_0x5C;
    u8 pad;
    u16 hhAttrMask;
} WUDDevInfo;

typedef struct WUDDevInfoList {
    WUDDevInfo *devInfo;
    struct WUDDevInfoList *prev;
    struct WUDDevInfoList *next;
} WUDDevInfoList;

typedef struct WUDControlBlock {
    WUDSyncDeviceCallback syncStdCB;
    WUDSyncDeviceCallback syncSmpCB;
    WUDClearDeviceCallback clearDevCB;
    u8 syncState;
    u8 delState;
    u8 linkKeyState;
    u8 stackState;
    u8 initState;
    u8 shutdownState;
    u8 devNums;
    u8 devSmpNums;
    WUDDevInfoList *smpListHead;
    WUDDevInfoList *smpListTail;
    WUDDevInfoList smpList[6];
    WUDDevInfoList *stdListHead;
    WUDDevInfoList *stdListTail;
    WUDDevInfoList stdList[10];
    WUDDevInfo stdDevs[10];
    WUDDevInfo smpDevs[6];
    u8 connectedNum;
    u8 linkedNum;
    u8 syncedNum;
    u8 syncFast;
    s8 syncLoopNum;
    u8 syncType;
    u8 connectable;
    u8 discoverable;
    WUDHidRecvCallback hidRecvCB;
    WUDHidConnCallback hidConnCB;
    WUDAllocFunc allocFunc;
    WUDFreeFunc freeFunc;
    u8 pairAddr[6];
    u8 hostAddr[6];
    s8 libStatus;
    u8 serialPortStatus;
    u8 pmID;
    s8 syncRssi;
    u8 _pad70a[4];
    OSAlarm alarm;
    u32 hhFlags;
    u16 bufferStatus0;
    u16 bufferStatus1;
} WUDControlBlock;

typedef struct SCBtDeviceInfo {
    u8 addr[6];
    u8 info[0x40];
} SCBtDeviceInfo;

typedef struct SCBtDeviceInfoArray {
    u8 num;
    SCBtDeviceInfo devices[16];
} SCBtDeviceInfoArray;

typedef struct WUDDiscResp {
    u8 devAddr[6];
    u8 devName[64];
    u8 pad[0xba];
    u32 services;
    u32 _pad104;
} WUDDiscResp;

typedef struct tBTM_PM_PWR_MD {
    u16 max;
    u16 min;
    u16 attempt;
    u16 timeout;
    u8 mode;
} tBTM_PM_PWR_MD;

typedef struct tBTA_DM_INQ {
    u8 mode;
    u8 duration;
    u8 max_resps;
    u8 filter_type;
    u8 filter_cond[6];
} tBTA_DM_INQ;

typedef struct tBTM_VERSION_INFO {
    u8 hci_version;
    u16 hci_revision;
    u8 lmp_version;
    u16 manufacturer;
    u16 lmp_subversion;
} tBTM_VERSION_INFO;

typedef struct tHID_DEV_DSCP_INFO {
    u16 dl_len;
    u8 *dsc_list;
} tHID_DEV_DSCP_INFO;

typedef struct tBTA_DM_AUTH_CMPL {
    u8 bd_addr[6];
    u8 bd_name[249];
    u8 key[16];
    u8 success;
} tBTA_DM_AUTH_CMPL;

typedef struct tBTA_DM_LINK_DOWN {
    u8 bd_addr[6];
    u8 status;
} tBTA_DM_LINK_DOWN;

typedef struct tBTA_DM_INQ_RES {
    u8 bd_addr[6];
    u8 dev_class[3];
    s8 rssi;
} tBTA_DM_INQ_RES;

typedef struct tBTA_DM_DISC_RES {
    u8 bd_addr[6];
    u8 bd_name[249];
    u8 pad;
    u32 services;
} tBTA_DM_DISC_RES;

typedef struct tBTM_BD_ADDR_LINK_KEY_PAIR {
    u8 bd_addr[6];
    u8 link_key[16];
} tBTM_BD_ADDR_LINK_KEY_PAIR;

typedef struct tBTM_RETURN_LINK_KEYS_EVT {
    u8 event;
    u8 num_keys;
} tBTM_RETURN_LINK_KEYS_EVT;

typedef struct tBTM_READ_STORED_LINK_KEY_COMPLETE {
    u8 event;
    u8 status;
    u16 max_keys;
    u16 read_keys;
} tBTM_READ_STORED_LINK_KEY_COMPLETE;

typedef struct tBTM_WRITE_STORED_LINK_KEY_COMPLETE {
    u8 event;
    u8 status;
    u8 num_keys;
} tBTM_WRITE_STORED_LINK_KEY_COMPLETE;

typedef struct tBTM_DELETE_STORED_LINK_KEY_COMPLETE {
    u8 event;
    u8 status;
    u16 num_keys;
} tBTM_DELETE_STORED_LINK_KEY_COMPLETE;

extern u8 _scFlush;
extern s64 __OSStartTime;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enabled);
extern void OSCreateAlarm(OSAlarm *alarm);
extern void OSSetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler);
extern void OSSetPeriodicAlarm(OSAlarm *alarm, s64 start, s64 period, OSAlarmHandler handler);
extern void OSCancelAlarm(OSAlarm *alarm);
extern s64 OSGetTime(void);
extern s64 __OSGetSystemTime(void);
extern void OSSwitchFiberEx(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *pc, void *sp);
extern void OSReport(const char *fmt, ...);
extern void OSPanic(const char *file, int line, const char *fmt, ...);
extern void *memset(void *s, int c, u32 n);
extern void *memcpy(void *dst, const void *src, u32 n);
extern int memcmp(const void *s1, const void *s2, u32 n);
extern void WUD_DEBUGPrint(const char *fmt, ...);
extern void WUDHidHostCallback(u8 event, void *pData);

extern void SCInit(void);
extern u32 SCCheckStatus(void);
extern BOOL SCGetBtDeviceInfoArray(SCBtDeviceInfoArray *info);
extern BOOL SCSetBtDeviceInfoArray(const SCBtDeviceInfoArray *info);
extern void SCFlushAsync(void (*cb)(u32 result));

extern void BTA_Init(void);
extern void BTA_EnableBluetooth(void (*cb)(u8 event, void *pData));
extern void BTA_DisableBluetooth(void);
extern void BTA_CleanUp(void (*cb)(u8 status));
extern void bta_sys_set_trace_level(u8 level);
extern void L2CA_SetTraceLevel(u8 level);
extern void SDP_SetTraceLevel(u8 level);
extern void BTA_DmSetVisibility(u8 disc_mode, u8 conn_mode);
extern void BTA_DmSearch(tBTA_DM_INQ *p_dm_inq, u32 services, void (*cb)(u8 event, void *pData));
extern void BTA_DmSearchCancel(void);
extern void BTA_DmSetDeviceName(char *p_name);
extern u8 BTA_DmAddDevice(u8 *bd_addr, u8 *link_key, u32 trusted_mask, u8 is_trusted);
extern u8 BTA_DmRemoveDevice(u8 *bd_addr);
extern void BTA_DmPinReply(u8 *bd_addr, u8 accept, u8 pin_len, u8 *p_pin);
extern void BTA_HhEnable(u8 sec_mask, void (*cb)(u8 event, void *pData));
extern void BTA_HhOpen(u8 *dev_bda, u8 mode, u8 sec_mask);
extern void BTA_HhAddDev(u8 *bda, u16 attr_mask, u8 sub_class, u8 app_id, tHID_DEV_DSCP_INFO dscp_info);
extern void BTA_HhRemoveDev(u8 dev_handle);
extern u8 BTM_SetPowerMode(u8 pm_id, u8 *remote_bda, tBTM_PM_PWR_MD *p_mode);
extern void btm_remove_acl(u8 *bd_addr);
extern u8 BTM_ReadStoredLinkKey(u8 *bd_addr, void (*cb)(void *pData));
extern u8 BTM_WriteStoredLinkKey(u8 num_keys, u8 *bd_addr, u8 *link_key, void (*cb)(void *pData));
extern u8 BTM_DeleteStoredLinkKey(u8 *bd_addr, void (*cb)(void *pData));
extern u8 BTM_ReadLocalVersion(tBTM_VERSION_INFO *p_vers);
extern u8 BTM_VendorSpecificCommand(u16 opcode, u8 param_len, u8 *p_param_buf, void (*cb)(void *pData));
extern u8 BTM_DeviceReset(void (*cb)(void *pData));
extern u8 BTM_SetDeviceClass(u8 *dev_class);
extern u8 BTM_RegisterForVSEvents(void (*cb)(u8 len, u8 *p));
extern u8 BTM_RegisterForDeviceStatusNotif(void (*cb)(u8 status));
extern u8 BTM_PmRegister(u8 mask, u8 *p_pm_id, void (*cb)(u8 *p_bda, u8 status, u16 value, u8 hci_status));
extern u8 BTM_WritePageTimeout(u16 timeout);
extern u8 BTM_SetDefaultLinkPolicy(u16 settings);
extern u8 BTM_SetDefaultLinkSuperTout(u16 timeout);
extern u8 BTM_SetAfhChannels(u8 first, u8 last);

/* Global BSS variables in exact layout order */
WUDControlBlock _wcb;
SCBtDeviceInfoArray _scArray;
WUDDiscResp _discResp __attribute__((aligned(8)));
OSAlarm _smpAlarm;
WUDDevInfo _work;
u8 *_dev_handle_to_bda[16];
u8 _wudStack[0x1000] __attribute__((aligned(32)));
u16 _dev_handle_queue_size[16];
u16 _dev_handle_notack_num[16];

/* SDA variables */
BOOL _initialized;
u8 _traceLevel;
u8 _removeCmd;
u8 _installedNum;
u8 _totalPatchNum;
u32 _patchAddr;
u32 _writtenSize;
u32 _patchSize;
s8 _discRssi;
u8 _discNum;

static u8 _report_desc[0xd9] = {
    0x05, 0x01, 0x09, 0x05, 0xa1, 0x01, 0x85, 0x10, 0x15, 0x00, 0x26, 0xff, 0x00, 0x75, 0x08, 0x95,
    0x01, 0x06, 0x00, 0xff, 0x09, 0x01, 0x91, 0x00, 0x85, 0x11, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00,
    0x85, 0x12, 0x95, 0x02, 0x09, 0x01, 0x91, 0x00, 0x85, 0x13, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00,
    0x85, 0x14, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00, 0x85, 0x15, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00,
    0x85, 0x16, 0x95, 0x15, 0x09, 0x01, 0x91, 0x00, 0x85, 0x17, 0x95, 0x06, 0x09, 0x01, 0x91, 0x00,
    0x85, 0x18, 0x95, 0x15, 0x09, 0x01, 0x91, 0x00, 0x85, 0x19, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00,
    0x85, 0x1a, 0x95, 0x01, 0x09, 0x01, 0x91, 0x00, 0x85, 0x20, 0x95, 0x06, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x21, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00, 0x85, 0x22, 0x95, 0x04, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x30, 0x95, 0x02, 0x09, 0x01, 0x81, 0x00, 0x85, 0x31, 0x95, 0x05, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x32, 0x95, 0x0a, 0x09, 0x01, 0x81, 0x00, 0x85, 0x33, 0x95, 0x11, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x34, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00, 0x85, 0x35, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x36, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00, 0x85, 0x37, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x3d, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00, 0x85, 0x3e, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00,
    0x85, 0x3f, 0x95, 0x15, 0x09, 0x01, 0x81, 0x00, 0xc0
};

extern u8 _patch_bin[188];

static u8 _patch_tbl[92];

/* Function prototypes */
void DEBUGPrint(const char *fmt, ...);
void *App_MEMAlloc(u32 size);
u8 App_MEMfree(void *ptr);
void SyncFlushCallback(u32 result);
void DeleteFlushCallback(u32 result);
void ShutFlushCallback(u32 result);
void _resumeSmpSync(OSAlarm *alarm, void *context);
u8 WUDiIsSyncDisabled(void);
u8 WUDiSaveDeviceToNand(void);
u8 WUDiSyncDone(void);
void SyncHandler(void);
void SyncHandler0(OSAlarm *alarm, void *context);
u8 WUDiTerminateDevice(void);
u8 WUDiDeleteDevice(void);
void DeleteAllHandler(void);
void DeleteAllHandler0(OSAlarm *alarm, void *context);
u8 WUDiClearUnregisteredDevice(void);
void EnableStackHandler(void);
void EnableStackHandler0(OSAlarm *alarm, void *context);
u8 WUDiGetRegisteredDevice(void);
void InitHandler(void);
void InitHandler0(OSAlarm *alarm, void *context);
void ShutdownHandler(void);
void ShutdownHandler0(OSAlarm *alarm, void *context);
void InitCore(void);
BOOL WUDInit(void);
void WUDRegisterAllocator(WUDAllocFunc alloc, WUDFreeFunc free);
void WUDShutdown(void);
void _WUDiDeadDataAnchor(void);
WUDClearDeviceCallback WUDSetClearDeviceCallback(WUDClearDeviceCallback cb);
BOOL WUDStartSyncDevice(void);
BOOL WUDCancelSyncDevice(void);
BOOL WUDStartClearDevice(void);
BOOL StartSyncDevice(u8 syncType, s8 syncLoopNum, u8 syncFast);
s32 WUDGetStatus(void);
u8 WUDGetBufferStatus(void);
void WUDSetSniffMode(u8 *bda, s32 interval);
WUDSyncDeviceCallback WUDSetSyncDeviceCallback(WUDSyncDeviceCallback cb);
BOOL StartSyncDevice(u8 syncType, s8 syncLoopNum, u8 syncFast);
BOOL WUDStartSyncSimple(void);
BOOL WUDStopSyncSimple(void);
BOOL WUDSetDisableChannel(s8 afhChannel);
WUDHidRecvCallback WUDSetHidRecvCallback(WUDHidRecvCallback cb);
WUDHidConnCallback WUDSetHidConnCallback(WUDHidConnCallback cb);
void WUDSetVisibility(u8 disc, u8 conn);
void reset_again_cb(void *pData);
void remove_patch_cb(void *pData);
void write_patch_cb(void *pData);
void install_patch_cb(void *pData);
void WUDiInitSub(void);
void WUDiRegisterDevice(u8 *bda);
void WUDiRemoveDevice(u8 *bda);
WUDDevInfo *WUDiGetDevInfo(u8 *bda);
WUDDevInfo *WUDiGetNewDevInfo(void);
void WUDiMoveTopSmpDevInfoPtr(WUDDevInfo *pInfo);
void WUDiMoveBottomSmpDevInfoPtr(WUDDevInfo *pInfo);
void WUDiMoveTopOfDisconnectedSmpDevice(WUDDevInfo *pInfo);
void WUDiMoveTopStdDevInfoPtr(WUDDevInfo *pInfo);
void WUDiMoveBottomStdDevInfoPtr(WUDDevInfo *pInfo);
void WUDiMoveTopOfDisconnectedStdDevice(WUDDevInfo *pInfo);
void CleanupCallback(u8 status);
void WUDSecurityCallback(u8 event, void *pData);
void WUDSearchCallback(u8 event, void *pData);
void WUDVendorSpecificCallback(u8 len, u8 *p);
void WUDDeviceStatusCallback(u8 status);
void WUDStoredLinkKeyCallback(void *pData);
void WUDPowerManagerCallback(u8 *p_bda, u8 status, u16 value, u8 hci_status);
u8 *_WUDGetDevAddr(u8 handle);
u16 _WUDGetQueuedSize(s8 handle);
u16 _WUDGetNotAckedSize(s8 handle);
u8 _WUDGetLinkNumber(void);

static inline u8 WUDiGetLinkedNum(void)
{
    BOOL enabled = OSDisableInterrupts();
    u8 num = _wcb.linkedNum;
    OSRestoreInterrupts(enabled);
    return num;
}

static inline u8 WUDiGetConnectedNum(void)
{
    BOOL enabled = OSDisableInterrupts();
    u8 num = _wcb.connectedNum;
    OSRestoreInterrupts(enabled);
    return num;
}

static inline BOOL WUDiIsBusy(void)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled = OSDisableInterrupts();
    if (pWcb->syncState == 0 && pWcb->delState == 0 &&
        pWcb->stackState == 4 && pWcb->initState == 4) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

static inline WUDDevInfo *WUDiGetDevInfoByIndex(s32 idx)
{
    BOOL enabled = OSDisableInterrupts();
    WUDDevInfo *pInfo;
    if (idx >= 0 && idx < 10) {
        pInfo = &_wcb.stdDevs[idx];
    } else {
        s32 n = idx - 10;
        pInfo = &_wcb.smpDevs[n];
    }
    OSRestoreInterrupts(enabled);
    return pInfo;
}

static inline void WUDiSetVisibility(u8 disc, u8 conn)
{
    BOOL enabled = OSDisableInterrupts();
    _wcb.discoverable = disc;
    _wcb.connectable = conn;
    OSRestoreInterrupts(enabled);
    BTA_DmSetVisibility(disc, conn);
}

static inline void WUDiSetSniffMode(u8 *bda, s32 interval)
{
    WUDControlBlock *pWcb = &_wcb;
    tBTM_PM_PWR_MD mode;
    if (interval > 0) {
        mode.mode = 2;
    } else {
        mode.mode = 0;
    }
    mode.max = (u16)interval;
    mode.min = (u16)interval;
    mode.attempt = 1;
    mode.timeout = 0;
    BTM_SetPowerMode(pWcb->pmID, bda, &mode);
}

void DEBUGPrint(const char *fmt, ...)
{
    (void)fmt;
}

void *App_MEMAlloc(u32 size)
{
    WUD_DEBUGPrint("App_MEMalloc\n");
    return _wcb.allocFunc(size);
}

u8 App_MEMfree(void *ptr)
{
    WUD_DEBUGPrint("App_MEMfree\n");
    return _wcb.freeFunc(ptr);
}

void SyncFlushCallback(u32 result)
{
    WUDControlBlock *pWcb = &_wcb;
    WUD_DEBUGPrint("SyncFlushCallback() : %d, Sync: %d\n", result, pWcb->syncState);
    if (pWcb->syncState != 0) {
        if (result == 0) {
            pWcb->syncState = 23;
        } else {
            pWcb->syncState = 0xff;
        }
    }
}

void DeleteFlushCallback(u32 result)
{
    WUDControlBlock *pWcb = &_wcb;
    WUD_DEBUGPrint("DeleteFlushCallback() : %d, Delete: %d\n", result, pWcb->delState);
    if (pWcb->delState != 0) {
        pWcb->delState = 8;
    }
}

void ShutFlushCallback(u32 result)
{
    WUDControlBlock *pWcb = &_wcb;
    WUD_DEBUGPrint("ShutFlushCallback() : %d, Shutdown: %d\n", result, pWcb->shutdownState);
    OSCancelAlarm(&pWcb->alarm);
    pWcb->shutdownState = 3;
    BTA_DisableBluetooth();
}

void _resumeSmpSync(OSAlarm *alarm, void *context)
{
    (void)alarm;
    (void)context;
    _wcb.syncState = 1;
}

u8 WUDiIsSyncDisabled(void)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    WUDDevInfo *pInfo;

    WUDiSetVisibility(0, 0);
    if (pWcb->syncLoopNum == 0) {
        return 14;
    }
    if (WUDiGetLinkedNum() == 4 && WUDiGetConnectedNum() == 4) {
        return 14;
    }
    if (pWcb->syncFast != 0) {
        for (i = 0; i < 16; i++) {
            pInfo = WUDiGetDevInfoByIndex(i);
            if (pInfo->status == 9) {
                WUDiSetSniffMode(pInfo->devAddr, 0);
                return 1;
            }
        }
    }
    if (pWcb->syncLoopNum > 0) {
        pWcb->syncLoopNum--;
    }
    return 2;
}

static BOOL WUDiCheckSC(void)
{
    return SCCheckStatus() != 1;
}

u8 WUDiSaveDeviceToNand(void)
{
    WUDDevInfoList *pList;
    u8 i;
    u8 num;
    BOOL enabled;

    if (!WUDiCheckSC()) {
        return 22;
    }
    memset(_scArray.devices, 0, sizeof(SCBtDeviceInfo) * 10);
    enabled = OSDisableInterrupts();
    num = _wcb.devNums;
    OSRestoreInterrupts(enabled);
    _scArray.num = num;

    for (i = 0, pList = _wcb.stdListHead; pList != NULL; pList = pList->next, i++) {
        memcpy(_scArray.devices[i].addr, pList->devInfo->devAddr, 6);
        memcpy(_scArray.devices[i].info, pList->devInfo->devName, 64);
    }
    WUD_DEBUGPrint("%d devices is stored into SC.\n", i);
    return (u8)((SCSetBtDeviceInfoArray(&_scArray) != 0) ? 25 : 22);
}

u8 WUDiSyncDone(void)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    WUDDevInfo *pInfo;
    WUDSyncDeviceCallback cb;

    if (pWcb->syncFast != 0) {
        for (i = 0; i < 16; i++) {
            pInfo = WUDiGetDevInfoByIndex(i);
            if (pInfo->status == 8) {
                WUDiSetSniffMode(pInfo->devAddr, 8);
                return 14;
            }
        }
    }
    OSCancelAlarm(&pWcb->alarm);
    WUDiSetVisibility(0, 1);
    cb = (pWcb->syncType == 0) ? pWcb->syncStdCB : pWcb->syncSmpCB;
    if (cb != NULL) {
        cb(1, pWcb->syncedNum);
    }
    WUD_DEBUGPrint("Pairing Done\n");
    return 0;
}

void SyncHandler(void)
{
    WUDControlBlock *pWcb = &_wcb;
    tBTA_DM_INQ inq;
    WUDDevInfo *pInfo;
    u8 nextState;
    u8 sec;
    BOOL enabled;

    switch (pWcb->syncState) {
    case 1:
        pWcb->syncState = WUDiIsSyncDisabled();
        break;
    case 2:
        inq.mode = 1;
        inq.max_resps = 1;
        inq.filter_type = 0;
        if (pWcb->syncFast != 0) {
            inq.duration = 3;
        } else if (pWcb->syncType == 0) {
            inq.duration = (u8)(((WUDiGetLinkedNum() == 3) ? 10 : 5) - pWcb->syncLoopNum);
        } else {
            inq.duration = (u8)((WUDiGetLinkedNum() == 3) ? 8 : 3);
        }
        _discNum = 0;
        memset(&_discResp, 0, sizeof(WUDDiscResp));
        BTA_DmSearch(&inq, 0, WUDSearchCallback);
        pWcb->syncState = 3;
        break;
    case 4:
        nextState = 1;
        if (_discNum != 0) {
            if (memcmp(_discResp.devName, "Nintendo RVL-CNT", 16) == 0 &&
                _discRssi > pWcb->syncRssi) {
                nextState = 5;
            }
        } else if (pWcb->syncType == 0) {
            nextState = 24;
            sec = (u8)((WUDiGetLinkedNum() == 3) ? 4 : 2);
            if (WUDiGetLinkedNum() == 4 && WUDiGetConnectedNum() == 4) {
                pWcb->syncState = 14;
            }
            WUDiSetVisibility(0, 1);
            OSCreateAlarm(&_smpAlarm);
            OSSetAlarm(&_smpAlarm, OSSecondsToTicks(sec), _resumeSmpSync);
        }
        pWcb->syncState = nextState;
        break;
    case 5:
        nextState = 17;
        pInfo = WUDiGetDevInfo(_discResp.devAddr);
        if (pInfo != NULL) {
            memcpy(&_work, pInfo, sizeof(WUDDevInfo));
            nextState = 16;
        }
        pWcb->syncState = nextState;
        break;
    case 16:
        _work.status = 1;
        switch (_work.UNK_0x5B) {
        case 0:
        case 2:
        case 4:
        case 5:
            if (pWcb->syncType == 0) {
                WUDiMoveBottomStdDevInfoPtr(&_work);
                WUDiRemoveDevice(_work.devAddr);
                nextState = 17;
            } else {
                _work.UNK_0x5B = 4;
                nextState = 15;
            }
            break;
        case 1:
        case 3:
            WUDiMoveBottomSmpDevInfoPtr(&_work);
            WUDiRemoveDevice(pWcb->smpListTail->devInfo->devAddr);
            nextState = 17;
            break;
        default:
            nextState = 15;
            break;
        }
        pWcb->syncState = nextState;
        break;
    case 17:
        _work.status = 1;
        _work.UNK_0x5B = (u8)((pWcb->syncType != 0) ? 1 : 0);
        memcpy(_work.devAddr, _discResp.devAddr, 6);
        memcpy(_work.devName, _discResp.devName, 64);
        memset(_work.linkKey, 0, 16);
        pWcb->syncState = 15;
        break;
    case 15:
        nextState = 0xff;
        if (memcmp(_discResp.devName, "Nintendo RVL-CNT", 16) == 0) {
            _work.status = 2;
            BTA_HhOpen(_work.devAddr, 0, 0x12);
            nextState = 6;
        }
        pWcb->syncState = nextState;
        break;
    case 18:
        switch (_work.UNK_0x5B) {
        case 1:
            nextState = 19;
            break;
        case 0:
            nextState = 20;
            break;
        case 5:
            nextState = 21;
            break;
        case 3:
            nextState = 23;
            break;
        case 4:
            nextState = 7;
            break;
        case 2:
            nextState = 7;
            break;
        default:
            break;
        }
        pWcb->syncState = nextState;
        break;
    case 19:
        enabled = OSDisableInterrupts();
        nextState = pWcb->devSmpNums;
        OSRestoreInterrupts(enabled);
        if (nextState == 6) {
            WUDiRemoveDevice(pWcb->smpListTail->devInfo->devAddr);
        }
        pInfo = WUDiGetNewDevInfo();
        memcpy(pInfo, &_work, sizeof(WUDDevInfo));
        WUDiRegisterDevice(pInfo->devAddr);
        WUDiMoveTopSmpDevInfoPtr(pInfo);
        _dev_handle_to_bda[pInfo->devHandle] = pInfo->devAddr;
        pWcb->syncState = 23;
        break;
    case 20:
        enabled = OSDisableInterrupts();
        nextState = pWcb->devNums;
        OSRestoreInterrupts(enabled);
        if (nextState == 10) {
            WUDiRemoveDevice(pWcb->stdListTail->devInfo->devAddr);
        }
        pInfo = WUDiGetNewDevInfo();
        memcpy(pInfo, &_work, sizeof(WUDDevInfo));
        WUDiRegisterDevice(pInfo->devAddr);
        WUDiMoveTopStdDevInfoPtr(pInfo);
        _dev_handle_to_bda[pInfo->devHandle] = pInfo->devAddr;
        pWcb->syncState = 7;
        break;
    case 21:
        WUDiMoveBottomSmpDevInfoPtr(&_work);
        WUDiRemoveDevice(pWcb->smpListTail->devInfo->devAddr);
        enabled = OSDisableInterrupts();
        nextState = pWcb->devNums;
        OSRestoreInterrupts(enabled);
        if (nextState == 10) {
            WUDiRemoveDevice(pWcb->stdListTail->devInfo->devAddr);
        }
        pInfo = WUDiGetNewDevInfo();
        memcpy(pInfo, &_work, sizeof(WUDDevInfo));
        WUDiRegisterDevice(pInfo->devAddr);
        WUDiMoveTopStdDevInfoPtr(pInfo);
        _dev_handle_to_bda[pInfo->devHandle] = pInfo->devAddr;
        pWcb->syncState = 7;
        break;
    case 7:
        if (pWcb->linkKeyState != 0) {
            nextState = 7;
        } else {
            pInfo = WUDiGetDevInfo(_work.devAddr);
            WUD_DEBUGPrint("write stored link key\n");
            WUD_DEBUGPrint("addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                           pInfo->devAddr[0], pInfo->devAddr[1], pInfo->devAddr[2],
                           pInfo->devAddr[3], pInfo->devAddr[4], pInfo->devAddr[5]);
            WUD_DEBUGPrint("key  : %02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x\n",
                           pInfo->linkKey[0], pInfo->linkKey[1], pInfo->linkKey[2], pInfo->linkKey[3],
                           pInfo->linkKey[4], pInfo->linkKey[5], pInfo->linkKey[6], pInfo->linkKey[7],
                           pInfo->linkKey[8], pInfo->linkKey[9], pInfo->linkKey[10], pInfo->linkKey[11],
                           pInfo->linkKey[12], pInfo->linkKey[13], pInfo->linkKey[14], pInfo->linkKey[15]);
            pWcb->linkKeyState = 2;
            BTM_WriteStoredLinkKey(1, pInfo->devAddr, pInfo->linkKey, WUDStoredLinkKeyCallback);
            nextState = 8;
        }
        pWcb->syncState = nextState;
        break;
    case 8:
        pWcb->syncState = (u8)((pWcb->linkKeyState == 0) ? 22 : 8);
        break;
    case 22:
        pWcb->syncState = WUDiSaveDeviceToNand();
        break;
    case 25:
        enabled = OSDisableInterrupts();
        pWcb->syncState = 13;
        OSRestoreInterrupts(enabled);
        SCFlushAsync(SyncFlushCallback);
        break;
    case 10:
        nextState = 10;
        if (pWcb->linkKeyState == 0) {
            WUDiRemoveDevice(pWcb->pairAddr);
            nextState = 20;
        }
        pWcb->syncState = nextState;
        break;
    case 23:
        pWcb->syncedNum++;
        memset(&_work, 0, sizeof(WUDDevInfo));
        pWcb->syncState = (u8)((pWcb->syncType == 0) ? 14 : 1);
        break;
    case 0xff:
        memset(&_work, 0, sizeof(WUDDevInfo));
        pWcb->syncState = (u8)((pWcb->syncType == 0) ? 14 : 1);
        break;
    case 14:
        pWcb->syncState = WUDiSyncDone();
        break;
    case 3:
        if (WUDiGetLinkedNum() == 4 && WUDiGetConnectedNum() == 4) {
            WUD_DEBUGPrint("Cancel searching because 4 connections exist.\n");
            BTA_DmSearchCancel();
            nextState = 26;
        } else {
            nextState = 3;
        }
        pWcb->syncState = nextState;
        break;
    case 6:
    case 13:
    case 24:
    case 26:
        break;
    default:
        WUD_DEBUGPrint("WARNING: Illigal status\n");
        break;
    }
}

void SyncHandler0(OSAlarm *alarm, void *context)
{
    OSSwitchFiberEx((u32)alarm, (u32)context, 0, 0, SyncHandler, &_wudStack[0x1000]);
}

u8 WUDiTerminateDevice(void)
{
    s32 i;
    WUDDevInfo *pInfo;
    WUDControlBlock *pWcb = &_wcb;

    pInfo = pWcb->stdDevs;
    for (i = 0; i < 10; i++, pInfo++) {
        if (pInfo->status > 1) {
            btm_remove_acl(pInfo->devAddr);
        }
    }
    pInfo = pWcb->smpDevs;
    for (i = 0; i < 6; i++, pInfo++) {
        if (pInfo->status > 1) {
            btm_remove_acl(pInfo->devAddr);
        }
    }
    return 3;
}

u8 WUDiDeleteDevice(void)
{
    s32 i;
    WUDDevInfo *pInfo;
    WUDControlBlock *pWcb = &_wcb;

    if (WUDiGetLinkedNum() != 0) {
        return 3;
    }
    pInfo = pWcb->stdDevs;
    for (i = 0; i < 10; i++, pInfo++) {
        if (pInfo->status == 1) {
            WUDiRemoveDevice(pInfo->devAddr);
        }
    }
    pInfo = pWcb->smpDevs;
    for (i = 0; i < 6; i++, pInfo++) {
        if (pInfo->status == 1) {
            WUDiRemoveDevice(pInfo->devAddr);
        }
    }
    return 5;
}

void DeleteAllHandler(void)
{
    WUDControlBlock *pWcb = &_wcb;
    u8 conn;
    BOOL enabled;

    pWcb->syncState = 0;
    switch (pWcb->delState) {
    case 1:
        BTA_DmSetVisibility(0, 0);
        pWcb->delState = 2;
        break;
    case 2:
        pWcb->delState = WUDiTerminateDevice();
        break;
    case 3:
        pWcb->delState = WUDiDeleteDevice();
        break;
    case 5:
        if (SCCheckStatus() != 1) {
            memset(&_scArray, 0, sizeof(SCBtDeviceInfoArray));
            if (SCSetBtDeviceInfoArray(&_scArray) != 0) {
                pWcb->delState = 6;
                SCFlushAsync(DeleteFlushCallback);
            }
        }
        break;
    case 8:
        enabled = OSDisableInterrupts();
        conn = pWcb->connectable;
        OSRestoreInterrupts(enabled);
        WUDiSetVisibility(0, conn);
        OSCancelAlarm(&pWcb->alarm);
        pWcb->delState = 0;
        if (pWcb->clearDevCB != NULL) {
            pWcb->clearDevCB(1);
        }
        pWcb->delState = 0;
        break;
    case 0:
    case 4:
    case 6:
    case 7:
        break;
    }
}

void DeleteAllHandler0(OSAlarm *alarm, void *context)
{
    OSSwitchFiberEx((u32)alarm, (u32)context, 0, 0, DeleteAllHandler, &_wudStack[0x1000]);
}

u8 WUDiClearUnregisteredDevice(void)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    WUDDevInfo *pInfo;
    WUDDevInfo *pDev;
    BOOL enabled;

    if (pWcb->linkKeyState == 0) {
        for (i = 0; i < 16; i++) {
            pInfo = WUDiGetDevInfoByIndex(i);
            if (pInfo->status != 0) {
                if (pInfo->UNK_0x5C == 1) {
                    pWcb->linkKeyState = 3;
                    BTM_DeleteStoredLinkKey(pInfo->devAddr, WUDStoredLinkKeyCallback);
                    pInfo->UNK_0x5C = 0;
                    return 2;
                } else if (pInfo->UNK_0x5C != 3) {
                    pDev = WUDiGetDevInfo(pInfo->devAddr);
                    if (pDev != NULL) {
                        enabled = OSDisableInterrupts();
                        memset(pDev, 0, sizeof(WUDDevInfo));
                        OSRestoreInterrupts(enabled);
                    }
                }
            }
        }
        return 3;
    }
    return 2;
}

void EnableStackHandler(void)
{
    WUDControlBlock *pWcb = &_wcb;
    tBTM_VERSION_INFO version;

    switch (pWcb->stackState) {
    case 1:
        if (pWcb->hhFlags == 1) {
            pWcb->linkKeyState = 1;
            BTM_ReadStoredLinkKey(NULL, WUDStoredLinkKeyCallback);
        }
        pWcb->stackState = 2;
        break;
    case 2:
        pWcb->stackState = WUDiClearUnregisteredDevice();
        break;
    case 3:
        {
            u8 nextState;
            if (pWcb->linkKeyState == 0) {
                OSCancelAlarm(&pWcb->alarm);
                BTM_ReadLocalVersion(&version);
                WUD_DEBUGPrint("hci_version   : %02x\n", version.hci_version);
                WUD_DEBUGPrint("hci_revision  : %04x\n", version.hci_revision);
                WUD_DEBUGPrint("lmp_version   : %02x\n", version.lmp_version);
                WUD_DEBUGPrint("lmp_subversion: %04x\n", version.lmp_subversion);
                WUD_DEBUGPrint("manufacturer  : %04x\n", version.manufacturer);
                WUD_DEBUGPrint(" ==> 2045 firmware ver.002.003.014.%d\n", version.hci_revision & 0xfff);
                if ((version.hci_revision & 0xfff) == 0xa7) {
                    WUD_DEBUGPrint("WUDiAppendRuntimePatch()\n");
                    _patchAddr = (u32)((((((_patch_bin[3] << 8) + _patch_bin[2]) << 8) + _patch_bin[1]) << 8) + _patch_bin[0]);
                    _patchSize = (u32)((((((_patch_bin[7] << 8) + _patch_bin[6]) << 8) + _patch_bin[5]) << 8) + _patch_bin[4]);
                    BTM_VendorSpecificCommand(0xfc4f, 1, &_removeCmd, remove_patch_cb);
                } else {
                    WUDiInitSub();
                }
                nextState = 4;
            } else {
                nextState = 2;
            }
            pWcb->stackState = nextState;
        }
        break;
    }
}

void EnableStackHandler0(OSAlarm *alarm, void *context)
{
    OSSwitchFiberEx((u32)alarm, (u32)context, 0, 0, EnableStackHandler, &_wudStack[0x1000]);
}

u8 WUDiGetRegisteredDevice(void)
{
    s32 i;
    WUDDevInfo *pInfo;

    memset(&_scArray, 0, sizeof(SCBtDeviceInfoArray));
    SCGetBtDeviceInfoArray(&_scArray);
    for (i = 0; i < _scArray.num; i++) {
        pInfo = WUDiGetNewDevInfo();
        memcpy(pInfo->devAddr, _scArray.devices[i].addr, 6);
        memcpy(pInfo->devName, _scArray.devices[i].info, 64);
        pInfo->status = 1;
        pInfo->UNK_0x5B = 0;
        pInfo->UNK_0x5C = 2;
        if (memcmp(pInfo->devName, "Nintendo RVL-CNT-01", 19) == 0) {
            pInfo->subclass = 2;
            pInfo->hhAttrMask = 0x8074;
            pInfo->appID = 3;
        }
        WUD_DEBUGPrint("addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pInfo->devAddr[0], pInfo->devAddr[1], pInfo->devAddr[2],
                       pInfo->devAddr[3], pInfo->devAddr[4], pInfo->devAddr[5]);
        WUD_DEBUGPrint("name : %s\n", pInfo->devName);
    }
    return 3;
}

void InitHandler(void)
{
    u8 nextState;
    WUDControlBlock *pWcb = &_wcb;

    switch (pWcb->initState) {
    case 1:
        nextState = 1;
        if (500 - (s32)OSTicksToMilliseconds((u32)__OSGetSystemTime() - (u32)__OSStartTime) < 0) {
            if (SCCheckStatus() != 1) {
                InitCore();
                nextState = 2;
            }
        }
        pWcb->initState = nextState;
        break;
    case 2:
        pWcb->initState = WUDiGetRegisteredDevice();
        break;
    case 3:
        OSCancelAlarm(&pWcb->alarm);
        pWcb->libStatus = 1;
        BTA_EnableBluetooth(WUDSecurityCallback);
        pWcb->initState = 4;
        break;
    }
}

void InitHandler0(OSAlarm *alarm, void *context)
{
    OSSwitchFiberEx((u32)alarm, (u32)context, 0, 0, InitHandler, &_wudStack[0x1000]);
}

void ShutdownHandler(void)
{
    WUDControlBlock *pWcb = &_wcb;
    u8 state;

    switch (pWcb->shutdownState) {
    case 1:
        if (SCCheckStatus() != 1 && SCSetBtDeviceInfoArray(&_scArray) != 0) {
            SCFlushAsync(ShutFlushCallback);
            state = 2;
        } else {
            state = 1;
        }
        pWcb->shutdownState = state;
        break;
    case 2:
        break;
    }
}

void ShutdownHandler0(OSAlarm *alarm, void *context)
{
    OSSwitchFiberEx((u32)alarm, (u32)context, 0, 0, ShutdownHandler, &_wudStack[0x1000]);
}

void InitCore(void)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    BOOL enabled;

    WUD_DEBUGPrint("InitCore\n");
    for (i = 0; i < 16; i++) {
        _dev_handle_to_bda[i] = NULL;
        _dev_handle_queue_size[i] = 0;
        _dev_handle_notack_num[i] = 0;
    }

    pWcb->smpListTail = &pWcb->smpList[5];
    pWcb->smpListHead = &pWcb->smpList[0];
    for (i = 0; i < 6; i++) {
        pWcb->smpList[i].devInfo = &pWcb->smpDevs[5 - i];
        pWcb->smpList[i].prev = (i == 0) ? NULL : &pWcb->smpList[i - 1];
        pWcb->smpList[i].next = (i == 5) ? NULL : &pWcb->smpList[i + 1];
    }

    pWcb->stdListTail = &pWcb->stdList[9];
    pWcb->stdListHead = &pWcb->stdList[0];
    for (i = 0; i < 10; i++) {
        pWcb->stdList[i].devInfo = &pWcb->stdDevs[i];
        pWcb->stdList[i].prev = (i == 0) ? NULL : &pWcb->stdList[i - 1];
        pWcb->stdList[i].next = (i == 9) ? NULL : &pWcb->stdList[i + 1];
    }

    pWcb->syncState = 0;
    pWcb->linkKeyState = 0;
    pWcb->delState = 0;
    pWcb->stackState = 0;
    pWcb->initState = 0;
    pWcb->shutdownState = 0;
    pWcb->syncFast = 0;
    pWcb->syncType = 0;
    pWcb->syncLoopNum = 1;
    pWcb->connectable = 0;
    pWcb->discoverable = 0;
    pWcb->libStatus = 0;
    pWcb->pmID = 0;
    pWcb->syncRssi = -65;
    memset(pWcb->hostAddr, 0, 6);
    memset(pWcb->pairAddr, 0, 6);
    pWcb->bufferStatus0 = 0;
    pWcb->bufferStatus1 = 10;

    enabled = OSDisableInterrupts();
    memset(pWcb->stdDevs, 0, sizeof(pWcb->stdDevs));
    memset(pWcb->smpDevs, 0, sizeof(pWcb->smpDevs));
    pWcb->devNums = 0;
    pWcb->devSmpNums = 0;
    pWcb->connectedNum = 0;
    pWcb->linkedNum = 0;
    pWcb->syncedNum = 0;
    OSRestoreInterrupts(enabled);
}

BOOL WUDInit(void)
{
    WUDControlBlock *pWcb = &_wcb;
    if (_initialized != 0) {
        return 0;
    }
    WUD_DEBUGPrint("BTA_Init() is started\n");
    BTA_Init();
    bta_sys_set_trace_level(_traceLevel);
    L2CA_SetTraceLevel(_traceLevel);
    SDP_SetTraceLevel(_traceLevel);
    WUD_DEBUGPrint("BTA_Init() is done\n");

    pWcb->syncStdCB = NULL;
    pWcb->syncSmpCB = NULL;
    pWcb->clearDevCB = NULL;
    pWcb->hidConnCB = NULL;
    pWcb->hidRecvCB = NULL;
    pWcb->initState = 1;
    SCInit();
    OSCreateAlarm(&pWcb->alarm);
    OSSetPeriodicAlarm(&pWcb->alarm, OSGetTime(), OSMillisecondsToTicks(10), InitHandler0);
    _initialized = 1;
    return 1;
}

void WUDRegisterAllocator(WUDAllocFunc alloc, WUDFreeFunc free)
{
    BOOL enabled = OSDisableInterrupts();
    _wcb.allocFunc = alloc;
    _wcb.freeFunc = free;
    OSRestoreInterrupts(enabled);
}

void WUDShutdown(void)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfoList *pList;
    BOOL enabled;
    s32 i;

    WUD_DEBUGPrint("WUDShutdown()\n");
    WUDiSetVisibility(0, 0);
    enabled = OSDisableInterrupts();
    if (WUDiIsBusy()) {
        OSCancelAlarm(&pWcb->alarm);
    }
    memset(_scArray.devices, 0, sizeof(SCBtDeviceInfo) * 10);
    pList = _wcb.stdListHead;
    i = 0;
    while (pList != NULL) {
        memcpy(_scArray.devices[i].addr, pList->devInfo->devAddr, 6);
        memcpy(_scArray.devices[i].info, pList->devInfo->devName, 64);
        pList = pList->next;
        i++;
    }
    pWcb->shutdownState = 1;
    OSCreateAlarm(&pWcb->alarm);
    OSSetPeriodicAlarm(&pWcb->alarm, OSGetTime(), OSMillisecondsToTicks(10), ShutdownHandler0);
    pWcb->libStatus = 4;
    OSRestoreInterrupts(enabled);
}

s32 WUDGetStatus(void)
{
    BOOL enabled = OSDisableInterrupts();
    s8 status = _wcb.libStatus;
    OSRestoreInterrupts(enabled);
    return status;
}

u8 WUDGetBufferStatus(void)
{
    BOOL enabled = OSDisableInterrupts();
    u8 status = (u8)(_wcb.bufferStatus1 - _wcb.bufferStatus0);
    OSRestoreInterrupts(enabled);
    return status;
}

void WUDSetSniffMode(u8 *bda, s32 interval)
{
    WUDiSetSniffMode(bda, interval);
}

WUDSyncDeviceCallback WUDSetSyncDeviceCallback(WUDSyncDeviceCallback cb)
{
    BOOL enabled;
    WUDSyncDeviceCallback old;

    WUD_DEBUGPrint("WUDSetSyncDeviceCallback\n");
    enabled = OSDisableInterrupts();
    old = _wcb.syncSmpCB;
    _wcb.syncSmpCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

WUDClearDeviceCallback WUDSetClearDeviceCallback(WUDClearDeviceCallback cb)
{
    BOOL enabled;
    WUDClearDeviceCallback old;
    WUD_DEBUGPrint("WUDSetClearDeviceCallback\n");
    enabled = OSDisableInterrupts();
    old = _wcb.clearDevCB;
    _wcb.clearDevCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

BOOL WUDStartSyncDevice(void)
{
    BOOL res;
    WUD_DEBUGPrint("WUDStartSyncDevice()\n");
    res = StartSyncDevice(0, 3, 0);
    return res;
}

BOOL StartSyncDevice(u8 syncType, s8 syncLoopNum, u8 syncFast)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    BOOL res = 0;
    s32 status;

    enabled = OSDisableInterrupts();
    status = pWcb->libStatus;
    OSRestoreInterrupts(enabled);
    if ((u32)status == 3U && !WUDiIsBusy()) {
        enabled = OSDisableInterrupts();
        pWcb->syncState = 1;
        pWcb->syncLoopNum = syncLoopNum;
        pWcb->syncType = syncType;
        pWcb->syncFast = (u8)((syncFast != 0) ? 1 : 0);
        pWcb->syncedNum = 0;
        OSCreateAlarm(&pWcb->alarm);
        OSSetPeriodicAlarm(&pWcb->alarm, OSGetTime(), OSMillisecondsToTicks(20), SyncHandler0);
        OSRestoreInterrupts(enabled);
        res = 1;
    }
    return res;
}

BOOL WUDStartSyncSimple(void)
{
    BOOL res;
    BOOL enabled;
    WUDSyncDeviceCallback cb;

    WUD_DEBUGPrint("WUDStartSyncSimple()\n");
    res = StartSyncDevice(1, -1, 1);
    enabled = OSDisableInterrupts();
    cb = _wcb.syncSmpCB;
    OSRestoreInterrupts(enabled);
    if (!res && cb != NULL) {
        cb(-1, 0);
    }
    return res;
}

BOOL WUDCancelSyncDevice(void)
{
    BOOL enabled;
    WUD_DEBUGPrint("WUDCancelSyncDevice()\n");
    enabled = OSDisableInterrupts();
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL WUDStopSyncSimple(void)
{
    BOOL enabled;
    BOOL res;
    WUDControlBlock *pWcb;

    WUD_DEBUGPrint("WUDStopSyncSimple()\n");
    res = 0;
    pWcb = &_wcb;
    enabled = OSDisableInterrupts();
    if (pWcb->libStatus == 3) {
        if (pWcb->syncLoopNum != 0) {
            if (pWcb->syncState == 3) {
                BTA_DmSearchCancel();
            }
            pWcb->syncLoopNum = 0;
        }
        res = 1;
    }
    OSRestoreInterrupts(enabled);
    return res;
}

BOOL WUDStartClearDevice(void)
{
    BOOL enabled;
    WUD_DEBUGPrint("WUDStartClearDevice()\n");
    enabled = OSDisableInterrupts();
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL WUDSetDisableChannel(s8 afhChannel)
{
    BOOL res = 0;
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    s32 status;
    s32 first;
    s32 last;
    u8 ret;

    WUD_DEBUGPrint("WUDSetDisableChannel()\n");
    if (afhChannel < 0 || afhChannel > 13) {
        return 0;
    }
    enabled = OSDisableInterrupts();
    status = pWcb->libStatus;
    OSRestoreInterrupts(enabled);
    if ((u32)status == 3U) {
        if (afhChannel == 0) {
            first = 0xff;
            last = 0xff;
        } else {
            s32 center = (afhChannel + 1) * 5;
            first = center - 14;
            last = center + 14;
            if (first < 0) {
                first = 0;
            }
            if (last > 78) {
                last = 78;
            }
        }
        ret = BTM_SetAfhChannels((u8)first, (u8)last);
        WUD_DEBUGPrint("BTM_SetAfhChannels() : %d\n", ret);
        res = 1;
    }
    return res;
}

WUDHidRecvCallback WUDSetHidRecvCallback(WUDHidRecvCallback cb)
{
    BOOL enabled;
    WUDHidRecvCallback old;

    WUD_DEBUGPrint("WUDSetHidRecvCallback()\n");
    enabled = OSDisableInterrupts();
    old = _wcb.hidRecvCB;
    _wcb.hidRecvCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

WUDHidConnCallback WUDSetHidConnCallback(WUDHidConnCallback cb)
{
    BOOL enabled;
    WUDHidConnCallback old;

    WUD_DEBUGPrint("WUDSetHidConnCallback()\n");
    enabled = OSDisableInterrupts();
    old = _wcb.hidConnCB;
    _wcb.hidConnCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

u8 _patch_bin[188] = {
    0x70, 0x99, 0x08, 0x00, 0xb4, 0x00, 0x00, 0x00, 0x88, 0x43, 0xd1, 0x07, 0x09, 0x0c, 0x08, 0x43,
    0xa0, 0x62, 0x19, 0x23, 0xdb, 0x01, 0x33, 0x80, 0x7c, 0xf7, 0x88, 0xf8, 0x28, 0x76, 0x80, 0xf7,
    0x17, 0xff, 0x43, 0x78, 0xeb, 0x70, 0x19, 0x23, 0xdb, 0x01, 0x33, 0x87, 0x7c, 0xf7, 0xbc, 0xfb,
    0x0b, 0x60, 0xa3, 0x7b, 0x01, 0x49, 0x0b, 0x60, 0x90, 0xf7, 0x96, 0xfb, 0xd8, 0x1d, 0x08, 0x00,
    0x00, 0xf0, 0x04, 0xf8, 0x00, 0x23, 0x79, 0xf7, 0xe3, 0xfa, 0x00, 0x00, 0x00, 0xb5, 0x00, 0x23,
    0x11, 0x49, 0x0b, 0x60, 0x1d, 0x21, 0xc9, 0x03, 0x0b, 0x60, 0x7d, 0x20, 0x80, 0x01, 0x01, 0x38,
    0xfd, 0xd1, 0x0e, 0x4b, 0x0e, 0x4a, 0x13, 0x60, 0x47, 0x20, 0x00, 0x21, 0x96, 0xf7, 0x96, 0xff,
    0x46, 0x20, 0x00, 0x21, 0x96, 0xf7, 0x92, 0xff, 0x0a, 0x4a, 0x13, 0x68, 0x0a, 0x48, 0x03, 0x40,
    0x13, 0x60, 0x0a, 0x4a, 0x13, 0x68, 0x0a, 0x48, 0x03, 0x40, 0x13, 0x60, 0x09, 0x4a, 0x13, 0x68,
    0x09, 0x48, 0x03, 0x40, 0x13, 0x60, 0x00, 0xbd, 0x24, 0x80, 0x0e, 0x00, 0x81, 0x03, 0x0f, 0xfe,
    0x5c, 0x00, 0x0f, 0x00, 0x60, 0xfc, 0x0e, 0x00, 0xfe, 0xff, 0x00, 0x00, 0xfc, 0xfc, 0x0e, 0x00,
    0xff, 0x9f, 0x00, 0x00, 0x30, 0xfc, 0x0e, 0x00, 0x7f, 0xff, 0x00, 0x00
};

static u8 _patch_tbl[92] = {
    0x07, 0x20, 0xbc, 0x65, 0x01, 0x00, 0x84, 0x42, 0x09, 0xd2, 0x84, 0x42, 0x09, 0xd1, 0x21, 0x84,
    0x5a, 0x00, 0x00, 0x83, 0xf0, 0x74, 0xff, 0x09, 0x0c, 0x08, 0x43, 0x22, 0x00, 0x61, 0x00, 0x00,
    0x83, 0xf0, 0x40, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x23, 0xcc, 0x9f, 0x01, 0x00, 0x6f, 0xf0, 0xe4,
    0xfc, 0x03, 0x28, 0x7d, 0xd1, 0x24, 0x3c, 0x62, 0x01, 0x00, 0x28, 0x20, 0x00, 0xe0, 0x60, 0x8d,
    0x23, 0x68, 0x25, 0x04, 0x12, 0x01, 0x00, 0x20, 0x1c, 0x20, 0x1c, 0x24, 0xe0, 0xb0, 0x21, 0x26,
    0x74, 0x2f, 0x00, 0x00, 0x86, 0xf0, 0x18, 0xfd, 0x21, 0x4f, 0x3b, 0x60
};

void _WUDiDeadDataAnchor(void) {
    WUD_DEBUGPrint("start WUDiInitSub()\n");
    WUD_DEBUGPrint("");
    WUD_DEBUGPrint("WUDiAutoSync()\n");
    WUD_DEBUGPrint("WUDiCancelSync()\n");
    WUD_DEBUGPrint("WUDiDeleteAllLinkKeys()\n");
}


void WUDSetVisibility(u8 disc, u8 conn)
{
    WUDiSetVisibility(disc, conn);
}

void reset_again_cb(void *pData)
{
    (void)pData;
    WUDiInitSub();
}

void remove_patch_cb(void *pData)
{
    u8 buf[256];
    u8 len;
    s32 i;

    if (pData == NULL) {
        BTM_DeviceReset(reset_again_cb);
        return;
    }
    len = (u8)((_patchSize < 0xfb) ? _patchSize : 0xfb);
    buf[0] = (u8)_patchAddr;
    buf[1] = (u8)(_patchAddr >> 8);
    buf[2] = (u8)(_patchAddr >> 16);
    buf[3] = (u8)(_patchAddr >> 24);
    for (i = 0; i < len; i++) {
        buf[4 + i] = _patch_bin[8 + i];
    }
    _writtenSize = len;
    BTM_VendorSpecificCommand(0xfc4c, (u8)(len + 4), buf, write_patch_cb);
}

void write_patch_cb(void *pData)
{
    u8 buf1[256];
    u8 buf2[256];
    u8 len;
    u8 num;
    s32 size;
    u32 addr;
    s32 i;

    if (pData != NULL) {
        if (_writtenSize == _patchSize) {
            _installedNum = 0;
            _totalPatchNum = _patch_tbl[0];
            num = (u8)(((s32)_totalPatchNum < 19) ? _totalPatchNum : 19);
            buf1[0] = num;
            size = num * 13;
            memcpy(&buf1[1], &_patch_tbl[1], (u32)size);
            _installedNum += num;
            BTM_VendorSpecificCommand(0xfc4f, (u8)(size + 1), buf1, install_patch_cb);
        } else {
            len = (u8)(((_patchSize - _writtenSize) < 0xfb) ? (_patchSize - _writtenSize) : 0xfb);
            addr = _patchAddr + _writtenSize;
            buf2[0] = (u8)addr;
            buf2[1] = (u8)(addr >> 8);
            buf2[2] = (u8)(addr >> 16);
            buf2[3] = (u8)(addr >> 24);
            for (i = 0; i < len; i++) {
                buf2[4 + i] = _patch_bin[8 + _writtenSize + i];
            }
            _writtenSize += len;
            BTM_VendorSpecificCommand(0xfc4c, (u8)(len + 4), buf2, write_patch_cb);
        }
    } else {
        BTM_DeviceReset(reset_again_cb);
    }
}

void install_patch_cb(void *pData)
{
    u8 buf[256];
    u8 num;
    s32 size;

    if (pData != NULL) {
        if (_totalPatchNum == _installedNum) {
            BTM_DeviceReset(reset_again_cb);
        } else {
            s32 rem = _totalPatchNum - _installedNum;
            num = (u8)((rem < 19) ? rem : 19);
            buf[0] = num;
            size = num * 13;
            memcpy(&buf[1], _patch_tbl + _installedNum * 13 + 1, (u32)size);
            _installedNum += num;
            BTM_VendorSpecificCommand(0xfc4f, (u8)(size + 1), buf, install_patch_cb);
        }
    } else {
        BTM_DeviceReset(reset_again_cb);
    }
}

void WUDiInitSub(void)
{
    WUDControlBlock *pWcb = &_wcb;
    char devName[4] = "Wii";
    u8 devClass[3] = {0x00, 0x04, 0x48};
    s32 i;
    BOOL enabled;

    WUD_DEBUGPrint("start WUDiInitSub()\n");
    BTA_DmSetDeviceName(devName);
    BTM_SetDeviceClass(devClass);
    BTM_RegisterForVSEvents(WUDVendorSpecificCallback);
    BTM_RegisterForDeviceStatusNotif(WUDDeviceStatusCallback);
    BTM_PmRegister(3, &pWcb->pmID, WUDPowerManagerCallback);
    BTM_WritePageTimeout(0x8000);
    BTM_SetDefaultLinkPolicy(5);
    BTM_SetDefaultLinkSuperTout(0x640);
    for (i = 0; i < 10; i++) {
        if (pWcb->stdDevs[i].status == 1) {
            WUDiRegisterDevice(pWcb->stdDevs[i].devAddr);
        }
    }
    enabled = OSDisableInterrupts();
    pWcb->libStatus = 3;
    OSRestoreInterrupts(enabled);
    WUDiSetVisibility(0, 1);
}

void WUDiRegisterDevice(u8 *bda)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo;
    u8 res;
    tHID_DEV_DSCP_INFO dscp;
    BOOL enabled;

    pInfo = WUDiGetDevInfo(bda);
    res = BTA_DmAddDevice(pInfo->devAddr, pInfo->linkKey, 0, 0);
    WUD_DEBUGPrint("BTA_DmAddDevice(): %d\n", res);
    if (memcmp(pInfo->devName, "Nintendo RVL-CNT", 16) == 0) {
        dscp.dl_len = 0xd9;
        dscp.dsc_list = (u8 *)_report_desc;
        WUD_DEBUGPrint("BTA_HhAddDev()\n");
        BTA_HhAddDev(pInfo->devAddr, pInfo->hhAttrMask, pInfo->subclass, pInfo->appID, dscp);
    }
    enabled = OSDisableInterrupts();
    if (pInfo->UNK_0x5B == 0 || pInfo->UNK_0x5B == 4 || pInfo->UNK_0x5B == 2 || pInfo->UNK_0x5B == 5) {
        pWcb->devNums++;
    } else {
        pWcb->devSmpNums++;
    }
    OSRestoreInterrupts(enabled);
}

void WUDiRemoveDevice(u8 *bda)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo;
    BOOL enabled;
    u8 res;

    enabled = OSDisableInterrupts();
    WUD_DEBUGPrint("WUDiRemoveDevice : \n");
    pInfo = WUDiGetDevInfo(bda);
    if (pInfo != NULL) {
        WUD_DEBUGPrint(" handle : %d,  addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pInfo->devHandle,
                       pInfo->devAddr[0], pInfo->devAddr[1], pInfo->devAddr[2],
                       pInfo->devAddr[3], pInfo->devAddr[4], pInfo->devAddr[5]);
        WUD_DEBUGPrint("remove device info from database.\n");
        if (memcmp(pInfo->devName, "Nintendo RVL-CNT", 16) == 0) {
            WUD_DEBUGPrint("BTA_HhRemoveDev()\n");
            WUD_DEBUGPrint(" handle : %d\n", pInfo->devHandle);
            BTA_HhRemoveDev(pInfo->devHandle);
        }
        res = BTA_DmRemoveDevice(pInfo->devAddr);
        WUD_DEBUGPrint("BTA_DmRemoveDevice(): %d\n", res);
        if (pInfo->UNK_0x5B == 0) {
            pWcb->devNums--;
        } else {
            pWcb->devSmpNums--;
        }
        memset(pInfo, 0, sizeof(WUDDevInfo));
    }
    OSRestoreInterrupts(enabled);
}

WUDDevInfo *WUDiGetDevInfo(u8 *bda)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo = NULL;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 10; i++) {
        if (memcmp(pWcb->stdDevs[i].devAddr, bda, 6) == 0) {
            pInfo = &pWcb->stdDevs[i];
            break;
        }
    }
    if (pInfo == NULL) {
        for (i = 0; i < 6; i++) {
            if (memcmp(pWcb->smpDevs[i].devAddr, bda, 6) == 0) {
                pInfo = &pWcb->smpDevs[i];
                break;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return pInfo;
}

WUDDevInfo *WUDiGetNewDevInfo(void)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo = NULL;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    if (pWcb->syncType == 0) {
        for (i = 0; i < 10; i++) {
            if (pWcb->stdDevs[i].status == 0) {
                WUD_DEBUGPrint("new entry index is %d\n", i);
                pInfo = &pWcb->stdDevs[i];
                break;
            }
        }
    } else {
        pInfo = pWcb->smpListTail->devInfo;
    }
    OSRestoreInterrupts(enabled);
    return pInfo;
}

void WUDiMoveTopSmpDevInfoPtr(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 6; i++) {
        if (memcmp(pWcb->smpList[i].devInfo->devAddr, pInfo->devAddr, 6) == 0) {
            if (memcmp(pWcb->smpListHead->devInfo->devAddr, pWcb->smpList[i].devInfo->devAddr, 6) == 0) {
                break;
            }
            pWcb->smpList[i].prev->next = pWcb->smpList[i].next;
            if (memcmp(pWcb->smpListTail->devInfo->devAddr, pWcb->smpList[i].devInfo->devAddr, 6) == 0) {
                pWcb->smpListTail = pWcb->smpList[i].prev;
            } else {
                pWcb->smpList[i].next->prev = pWcb->smpList[i].prev;
            }
            pWcb->smpList[i].next = pWcb->smpListHead;
            pWcb->smpListHead->prev = &pWcb->smpList[i];
            pWcb->smpListHead = &pWcb->smpList[i];
            pWcb->smpList[i].prev = NULL;
            break;
        }
    }
    OSRestoreInterrupts(enabled);
}

void WUDiMoveBottomSmpDevInfoPtr(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 6; i++) {
        if (memcmp(pWcb->smpList[i].devInfo->devAddr, pInfo->devAddr, 6) == 0) {
            if (memcmp(pWcb->smpListTail->devInfo->devAddr, pWcb->smpList[i].devInfo->devAddr, 6) == 0) {
                break;
            }
            pWcb->smpList[i].next->prev = pWcb->smpList[i].prev;
            if (memcmp(pWcb->smpListHead->devInfo->devAddr, pWcb->smpList[i].devInfo->devAddr, 6) == 0) {
                pWcb->smpListHead = pWcb->smpList[i].next;
            } else {
                pWcb->smpList[i].prev->next = pWcb->smpList[i].next;
            }
            pWcb->smpList[i].prev = pWcb->smpListTail;
            pWcb->smpListTail->next = &pWcb->smpList[i];
            pWcb->smpListTail = &pWcb->smpList[i];
            pWcb->smpList[i].next = NULL;
            break;
        }
    }
    OSRestoreInterrupts(enabled);
}

void WUDiMoveTopOfDisconnectedSmpDevice(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    BOOL enabled;
    WUDDevInfoList *pList;
    WUDDevInfo *pDev;
    u8 *pAddr;
    WUDDevInfoList *pHead;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 6; i++) {
        pAddr = pWcb->smpList[i].devInfo->devAddr;
        if (memcmp(pAddr, pInfo->devAddr, 6) == 0) {
            pHead = pWcb->smpListHead;
            for (pList = pHead; pList != NULL; pList = pList->next) {
                pDev = pList->devInfo;
                if (memcmp(pDev->devAddr, pInfo->devAddr, 6) == 0) {
                    continue;
                }
                if (pDev->status <= 1) {
                    if (memcmp(pHead->devInfo->devAddr, pAddr, 6) == 0) {
                        if (pList == pHead->next) {
                            break;
                        }
                        pWcb->smpListHead = pWcb->smpList[i].next;
                    } else {
                        pWcb->smpList[i].prev->next = pWcb->smpList[i].next;
                    }
                    pWcb->smpList[i].next->prev = pWcb->smpList[i].prev;
                    if (pList != pWcb->smpListHead) {
                        pWcb->smpList[i].prev = pList->prev;
                        pWcb->smpList[i].next = pList;
                        pList->prev->next = &pWcb->smpList[i];
                        pList->prev = &pWcb->smpList[i];
                    } else {
                        pWcb->smpList[i].prev = pList;
                        pWcb->smpList[i].next = pList->next;
                        pList->next->prev = &pWcb->smpList[i];
                        pList->next = &pWcb->smpList[i];
                    }
                    break;
                }
            }
        }
    }
    OSRestoreInterrupts(enabled);
}

void WUDiMoveTopStdDevInfoPtr(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 10; i++) {
        if (memcmp(pWcb->stdList[i].devInfo->devAddr, pInfo->devAddr, 6) == 0) {
            if (memcmp(pWcb->stdListHead->devInfo->devAddr, pWcb->stdList[i].devInfo->devAddr, 6) == 0) {
                break;
            }
            pWcb->stdList[i].prev->next = pWcb->stdList[i].next;
            if (memcmp(pWcb->stdListTail->devInfo->devAddr, pWcb->stdList[i].devInfo->devAddr, 6) == 0) {
                pWcb->stdListTail = pWcb->stdList[i].prev;
            } else {
                pWcb->stdList[i].next->prev = pWcb->stdList[i].prev;
            }
            pWcb->stdList[i].next = pWcb->stdListHead;
            pWcb->stdListHead->prev = &pWcb->stdList[i];
            pWcb->stdListHead = &pWcb->stdList[i];
            pWcb->stdList[i].prev = NULL;
            break;
        }
    }
    OSRestoreInterrupts(enabled);
}

void WUDiMoveBottomStdDevInfoPtr(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 10; i++) {
        if (memcmp(pWcb->stdList[i].devInfo->devAddr, pInfo->devAddr, 6) == 0) {
            if (memcmp(pWcb->stdListTail->devInfo->devAddr, pWcb->stdList[i].devInfo->devAddr, 6) == 0) {
                break;
            }
            pWcb->stdList[i].next->prev = pWcb->stdList[i].prev;
            if (memcmp(pWcb->stdListHead->devInfo->devAddr, pWcb->stdList[i].devInfo->devAddr, 6) == 0) {
                pWcb->stdListHead = pWcb->stdList[i].next;
            } else {
                pWcb->stdList[i].prev->next = pWcb->stdList[i].next;
            }
            pWcb->stdList[i].prev = pWcb->stdListTail;
            pWcb->stdListTail->next = &pWcb->stdList[i];
            pWcb->stdListTail = &pWcb->stdList[i];
            pWcb->stdList[i].next = NULL;
            break;
        }
    }
    OSRestoreInterrupts(enabled);
}

void WUDiMoveTopOfDisconnectedStdDevice(WUDDevInfo *pInfo)
{
    WUDControlBlock *pWcb = &_wcb;
    s32 i;
    BOOL enabled;
    WUDDevInfoList *pList;
    WUDDevInfo *pDev;
    u8 *pAddr;
    WUDDevInfoList *pHead;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 10; i++) {
        pAddr = pWcb->stdList[i].devInfo->devAddr;
        if (memcmp(pAddr, pInfo->devAddr, 6) == 0) {
            pHead = pWcb->stdListHead;
            for (pList = pHead; pList != NULL; pList = pList->next) {
                pDev = pList->devInfo;
                if (memcmp(pDev->devAddr, pInfo->devAddr, 6) == 0) {
                    continue;
                }
                if (pDev->status <= 1) {
                    if (memcmp(pHead->devInfo->devAddr, pAddr, 6) == 0) {
                        if (pList == pHead->next) {
                            break;
                        }
                        pWcb->stdListHead = pWcb->stdList[i].next;
                    } else {
                        pWcb->stdList[i].prev->next = pWcb->stdList[i].next;
                    }
                    pWcb->stdList[i].next->prev = pWcb->stdList[i].prev;
                    if (pList != pWcb->stdListHead) {
                        pWcb->stdList[i].prev = pList->prev;
                        pWcb->stdList[i].next = pList;
                        pList->prev->next = &pWcb->stdList[i];
                        pList->prev = &pWcb->stdList[i];
                    } else {
                        pWcb->stdList[i].prev = pList;
                        pWcb->stdList[i].next = pList->next;
                        pList->next->prev = &pWcb->stdList[i];
                        pList->next = &pWcb->stdList[i];
                    }
                    break;
                }
            }
        }
    }
    OSRestoreInterrupts(enabled);
}

void CleanupCallback(u8 status)
{
    WUDControlBlock *pWcb = &_wcb;
    if (status == 0) {
        _initialized = 0;
        pWcb->libStatus = 0;
    } else {
        WUD_DEBUGPrint("WARNING: USB_CLOSE_FAILURE!\n");
    }
}

void WUDSecurityCallback(u8 event, void *pData)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo;
    u8 *pAddr;
    u8 pin[6];
    BOOL enabled;
    tBTA_DM_AUTH_CMPL *pAuth;
    tBTA_DM_LINK_DOWN *pLinkDown;
    u8 i;

    WUD_DEBUGPrint("WUDSecurityCallback: ");
    switch (event) {
    case 0:
        memcpy(pWcb->hostAddr, pData, 6);
        WUD_DEBUGPrint("BTA_ENABLE_EVT\n");
        WUD_DEBUGPrint("host : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pWcb->hostAddr[0], pWcb->hostAddr[1], pWcb->hostAddr[2],
                       pWcb->hostAddr[3], pWcb->hostAddr[4], pWcb->hostAddr[5]);
        BTA_HhEnable(0x12, WUDHidHostCallback);
        pWcb->stackState = 1;
        OSCreateAlarm(&pWcb->alarm);
        OSSetPeriodicAlarm(&pWcb->alarm, OSGetTime(), OSMillisecondsToTicks(10), EnableStackHandler0);
        pWcb->libStatus = 2;
        break;
    case 1:
        WUD_DEBUGPrint("BTA_DISABLE_EVT\n");
        BTA_CleanUp(CleanupCallback);
        break;
    case 2:
        WUD_DEBUGPrint("BTA_DM_PIN_REQ_EVT\n");
        pAddr = (pWcb->syncType == 0) ? pWcb->hostAddr : (u8 *)pData;
        if (_work.UNK_0x5B == 4) {
            WUDiRemoveDevice(_work.devAddr);
            btm_remove_acl(_work.devAddr);
        }
        _work.UNK_0x5A = 1;
        enabled = OSDisableInterrupts();
        pin[0] = pAddr[5];
        pin[1] = pAddr[4];
        pin[2] = pAddr[3];
        pin[3] = pAddr[2];
        pin[4] = pAddr[1];
        pin[5] = pAddr[0];
        OSRestoreInterrupts(enabled);
        BTA_DmPinReply((u8 *)pData, 1, 6, pin);
        break;
    case 3:
        pAuth = (tBTA_DM_AUTH_CMPL *)pData;
        WUD_DEBUGPrint("BTA_DM_AUTH_CMPL_EVT\n");
        WUD_DEBUGPrint("  addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pAuth->bd_addr[0], pAuth->bd_addr[1], pAuth->bd_addr[2],
                       pAuth->bd_addr[3], pAuth->bd_addr[4], pAuth->bd_addr[5]);
        WUD_DEBUGPrint("  key  : %02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x\n",
                       pAuth->key[0], pAuth->key[1], pAuth->key[2], pAuth->key[3],
                       pAuth->key[4], pAuth->key[5], pAuth->key[6], pAuth->key[7],
                       pAuth->key[8], pAuth->key[9], pAuth->key[10], pAuth->key[11],
                       pAuth->key[12], pAuth->key[13], pAuth->key[14], pAuth->key[15]);
        WUD_DEBUGPrint("  result = %d\n", pAuth->success);
        if (pAuth->success != 0) {
            pInfo = WUDiGetDevInfo(pAuth->bd_addr);
            if (memcmp(_work.devAddr, pAuth->bd_addr, 6) == 0) {
                _work.status = 12;
                if (pInfo == NULL) {
                    pInfo = &_work;
                }
            }
            memcpy(pInfo->linkKey, pAuth->key, 16);
        }
        break;
    case 4:
        WUD_DEBUGPrint("BTA_DM_AUTHORIZE_EVT\n");
        break;
    case 5:
        pAddr = (u8 *)pData;
        WUD_DEBUGPrint("BTA_DM_LINK_UP_EVT\n");
        WUD_DEBUGPrint("   addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pAddr[0], pAddr[1], pAddr[2], pAddr[3], pAddr[4], pAddr[5]);
        pInfo = WUDiGetDevInfo(pAddr);
        if (pInfo == NULL && memcmp(pAddr, _work.devAddr, 6) == 0) {
            pInfo = &_work;
        }
        if (pInfo == NULL || WUDiGetLinkedNum() == 4) {
            btm_remove_acl(pAddr);
            WUD_DEBUGPrint("%s --> %02x:%02x:%02x:%02x:%02x:%02x\n",
                           (pInfo == NULL) ? "not paired" : "4 links exist",
                           pAddr[0], pAddr[1], pAddr[2], pAddr[3], pAddr[4], pAddr[5]);
        } else {
            pInfo->status = (u8)((pInfo->status == 2) ? 12 : 3);
            pWcb->linkedNum++;
        }
        break;
    case 6:
        pLinkDown = (tBTA_DM_LINK_DOWN *)pData;
        WUD_DEBUGPrint("BTA_DM_LINK_DOWN_EVT\n");
        WUD_DEBUGPrint("   addr : %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pLinkDown->bd_addr[0], pLinkDown->bd_addr[1], pLinkDown->bd_addr[2],
                       pLinkDown->bd_addr[3], pLinkDown->bd_addr[4], pLinkDown->bd_addr[5]);
        WUD_DEBUGPrint("result: %d\n", pLinkDown->status);
        pInfo = WUDiGetDevInfo(pLinkDown->bd_addr);
        if (pInfo != NULL) {
            pInfo->status = 1;
            pWcb->linkedNum--;
            if (memcmp(_work.devAddr, pLinkDown->bd_addr, 6) == 0) {
                pWcb->syncState = 0xff;
            }
            if (pLinkDown->status == 21) {
                for (i = 0; i < 4; i++) {
                    if (memcmp(_scArray.devices[10 + i].addr, pLinkDown->bd_addr, 6) == 0) {
                        memset(&_scArray.devices[10 + i], 0, sizeof(SCBtDeviceInfo));
                        _scFlush = 1;
                    }
                }
            }
        } else if (memcmp(_work.devAddr, pLinkDown->bd_addr, 6) == 0) {
            pWcb->syncState = 0xff;
            pWcb->linkedNum--;
        } else {
            WUD_DEBUGPrint("this device in not paired\n");
        }
        if (pWcb->linkedNum >= 250) {
            OSReport("WARNING: link num count is reset.\n");
            pWcb->linkedNum = 0;
        }
        break;
    case 7:
        WUD_DEBUGPrint("BTA_DM_SIG_STRENGTH_EVT\n");
        break;
    case 8:
        WUD_DEBUGPrint("BTA_DM_BUSY_LEVEL_EVT\n");
        break;
    }
}

void WUDSearchCallback(u8 event, void *pData)
{
    WUDControlBlock *pWcb = &_wcb;
    tBTA_DM_INQ_RES *pInq;
    tBTA_DM_DISC_RES *pDisc;
    u16 timeout;

    switch (event) {
    case 0:
        pInq = (tBTA_DM_INQ_RES *)pData;
        WUD_DEBUGPrint("INQUIRY RESULT: %02x:%02x:%02x:%02x:%02x:%02x   %02x%02x%02x   %d\n",
                       pInq->bd_addr[0], pInq->bd_addr[1], pInq->bd_addr[2],
                       pInq->bd_addr[3], pInq->bd_addr[4], pInq->bd_addr[5],
                       pInq->dev_class[0], pInq->dev_class[1], pInq->dev_class[2],
                       pInq->rssi);
        _discRssi = pInq->rssi;
        if (pWcb->syncFast == 1 || (pWcb->syncFast == 0 && WUDiGetLinkedNum() < 3)) {
            timeout = 0x12c0;
        } else {
            timeout = 0x8000;
        }
        BTM_WritePageTimeout(timeout);
        break;
    case 1:
        WUD_DEBUGPrint("INQUIRY_COMPLETED\n");
        break;
    case 2:
        pDisc = (tBTA_DM_DISC_RES *)pData;
        memcpy(_discResp.devAddr, pDisc->bd_addr, 6);
        memcpy(_discResp.devName, pDisc->bd_name, 64);
        _discResp.services = pDisc->services;
        _discNum++;
        WUD_DEBUGPrint("DISCOVER RESULT:  %02x:%02x:%02x:%02x:%02x:%02x   %s (%04x)\n",
                       _discResp.devAddr[0], _discResp.devAddr[1], _discResp.devAddr[2],
                       _discResp.devAddr[3], _discResp.devAddr[4], _discResp.devAddr[5],
                       _discResp.devName, _discResp.services);
        break;
    case 3:
        WUD_DEBUGPrint("DISCOVER COMPLETED\n");
        pWcb->syncState = 4;
        break;
    case 4:
        WUD_DEBUGPrint("SEARCH CANCEL\n\n");
        _discNum = 0;
        memset(&_discResp, 0, sizeof(WUDDiscResp));
        pWcb->syncState = 4;
        break;
    default:
        WUD_DEBUGPrint("Warning: Search Callback returns invalid event\n");
        break;
    }
}

void WUDVendorSpecificCallback(u8 len, u8 *p)
{
    BOOL enabled;
    WUDSyncDeviceCallback syncCB;
    WUDClearDeviceCallback clearCB;
    s32 busy;
    BOOL res;
    s32 status;
    (void)len;

    switch (p[0]) {
    case 8:
        WUD_DEBUGPrint("VSE:- INITIATE_PAIRING\n");
        WUD_DEBUGPrint("WUDiAutoSync()\n");
        enabled = OSDisableInterrupts();
        syncCB = _wcb.syncStdCB;
        busy = WUDiIsBusy() ? -1 : 0;
        OSRestoreInterrupts(enabled);
        if (syncCB != NULL) {
            syncCB(busy, 0);
        } else {
            WUD_DEBUGPrint("WUDStartSyncDevice()\n");
            res = StartSyncDevice(0, 3, 0);
            enabled = OSDisableInterrupts();
            syncCB = _wcb.syncStdCB;
            OSRestoreInterrupts(enabled);
            if (!res && syncCB != NULL) {
                syncCB(-1, 0);
            }
        }
        break;
    case 9:
        WUD_DEBUGPrint("VSE:- DELETE_ALL_KEYS\n");
        WUD_DEBUGPrint("WUDiDeleteAllLinkKeys()\n");
        enabled = OSDisableInterrupts();
        clearCB = _wcb.clearDevCB;
        busy = WUDiIsBusy() ? -1 : 0;
        OSRestoreInterrupts(enabled);
        if (clearCB != NULL) {
            clearCB(busy);
        } else {
            WUD_DEBUGPrint("WUDStartClearDevice()\n");
            enabled = OSDisableInterrupts();
            status = _wcb.libStatus;
            OSRestoreInterrupts(enabled);
            if (status == 3 && !WUDiIsBusy()) {
                enabled = OSDisableInterrupts();
                _wcb.delState = 1;
                OSCreateAlarm(&_wcb.alarm);
                OSSetPeriodicAlarm(&_wcb.alarm, OSGetTime(), OSMillisecondsToTicks(20), DeleteAllHandler0);
                OSRestoreInterrupts(enabled);
            }
        }
        break;
    case 10:
        WUD_DEBUGPrint("VSE:- SI_PORT_STATUS  status = %d\n", p[1]);
        _wcb.serialPortStatus = p[1];
        break;
    case 16:
        WUD_DEBUGPrint("VSE:- WATCH_DOG_RESET  HW error = %d\n", p[1]);
        OSPanic("WUD.c", 3877, "MODULE FATAL ERROR\n");
        break;
    }
}

void WUDDeviceStatusCallback(u8 status)
{
    WUD_DEBUGPrint("WUDDeviceStatusCallback\n");
    if (status == 2) {
        OSReport("---- WARNING: USB FATAL ERROR! ----\n");
    }
}

void WUDStoredLinkKeyCallback(void *pData)
{
    tBTM_RETURN_LINK_KEYS_EVT *pRet;
    tBTM_BD_ADDR_LINK_KEY_PAIR *pPair;
    WUDControlBlock *pWcb = &_wcb;
    tBTM_READ_STORED_LINK_KEY_COMPLETE *pRead;
    tBTM_WRITE_STORED_LINK_KEY_COMPLETE *pWrite;
    tBTM_DELETE_STORED_LINK_KEY_COMPLETE *pDel;
    WUDDevInfo *pInfo;
    s32 i;

    switch (*(u8 *)pData) {
    case 1:
        pRet = (tBTM_RETURN_LINK_KEYS_EVT *)pData;
        WUD_DEBUGPrint("BTM_CB_EVT_RETURN_LINK_KEYS\n");
        pPair = (tBTM_BD_ADDR_LINK_KEY_PAIR *)((u8 *)pData + 2);
        for (i = 0; i < pRet->num_keys; i++) {
            pInfo = WUDiGetDevInfo(pPair->bd_addr);
            WUD_DEBUGPrint("BD_ADDR:  %02x:%02x:%02x:%02x:%02x:%02x\n",
                           pPair->bd_addr[0], pPair->bd_addr[1], pPair->bd_addr[2],
                           pPair->bd_addr[3], pPair->bd_addr[4], pPair->bd_addr[5]);
            WUD_DEBUGPrint("LINKKEY: %02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x:%02x\n",
                           pPair->link_key[0], pPair->link_key[1], pPair->link_key[2], pPair->link_key[3],
                           pPair->link_key[4], pPair->link_key[5], pPair->link_key[6], pPair->link_key[7],
                           pPair->link_key[8], pPair->link_key[9], pPair->link_key[10], pPair->link_key[11],
                           pPair->link_key[12], pPair->link_key[13], pPair->link_key[14], pPair->link_key[15]);
            if (pInfo == NULL) {
                WUD_DEBUGPrint("this device is not stored in NAND\n");
                pInfo = WUDiGetNewDevInfo();
                if (pInfo == NULL) {
                    for (i = 0; i < 6; i++) {
                        if (pWcb->smpDevs[i].status == 0) {
                            pInfo = &pWcb->smpDevs[i];
                            break;
                        }
                    }
                }
                if (pInfo != NULL) {
                    pInfo->UNK_0x5C = 1;
                    pInfo->status = 1;
                    memcpy(pInfo->devAddr, pPair->bd_addr, 6);
                    memcpy(pInfo->linkKey, pPair->link_key, 16);
                }
            } else {
                memcpy(pInfo->devAddr, pPair->bd_addr, 6);
                memcpy(pInfo->linkKey, pPair->link_key, 16);
                if (pInfo->UNK_0x5C == 2) {
                    pInfo->UNK_0x5C = 3;
                }
                memcpy(pWcb->pairAddr, pPair->bd_addr, 6);
                WUD_DEBUGPrint("   LAST: %02x:%02x:%02x:%02x:%02x:%02x\n",
                               pWcb->pairAddr[0], pWcb->pairAddr[1], pWcb->pairAddr[2],
                               pWcb->pairAddr[3], pWcb->pairAddr[4], pWcb->pairAddr[5]);
            }
            pPair++;
        }
        break;
    case 2:
        pRead = (tBTM_READ_STORED_LINK_KEY_COMPLETE *)pData;
        WUD_DEBUGPrint("BTM_CB_EVT_READ_STORED_LINK_KEYS\n");
        WUD_DEBUGPrint("  status: %d  max_keys: %d  num_keys: %d\n",
                       pRead->status, pRead->max_keys, pRead->read_keys);
        pWcb->linkKeyState = 0;
        break;
    case 3:
        pWrite = (tBTM_WRITE_STORED_LINK_KEY_COMPLETE *)pData;
        WUD_DEBUGPrint("BTM_CB_EVT_WRITE_STORED_LINK_KEYS\n");
        WUD_DEBUGPrint("  status: %d  num_keys: %d\n",
                       pWrite->status, pWrite->num_keys);
        pWcb->linkKeyState = 0;
        break;
    case 4:
        pDel = (tBTM_DELETE_STORED_LINK_KEY_COMPLETE *)pData;
        WUD_DEBUGPrint("BTM_CB_EVT_DELETE_STORED_LINK_KEYS\n");
        WUD_DEBUGPrint("  status: %d  num_keys: %d\n",
                       pDel->status, pDel->num_keys);
        if (pDel->num_keys == 0) {
            WUD_DEBUGPrint("WARNING: no entry is deleted\n");
        }
        pWcb->linkKeyState = 0;
        break;
    default:
        OSPanic("WUD.c", 4029, "Unknown event\n");
        break;
    }
}

void WUDPowerManagerCallback(u8 *p_bda, u8 status, u16 value, u8 hci_status)
{
    WUDDevInfo *pInfo;
    (void)value;

    WUD_DEBUGPrint("WUDPowerManagerCallback\n");
    WUD_DEBUGPrint("hci_status = %d", hci_status);
    pInfo = WUDiGetDevInfo(p_bda);
    if (pInfo == NULL && memcmp(_work.devAddr, p_bda, 6) == 0) {
        pInfo = &_work;
    }
    switch (status) {
    case 0:
        pInfo->status = 8;
        break;
    case 2:
        pInfo->status = 9;
        break;
    case 1:
    default:
        break;
    }
    WUD_DEBUGPrint(" addr = %02x:%02x:%02x:%02x:%02x:%02x,  status = %d\n",
                   pInfo->devAddr[0], pInfo->devAddr[1], pInfo->devAddr[2],
                   pInfo->devAddr[3], pInfo->devAddr[4], pInfo->devAddr[5],
                   pInfo->status);
}

u8 *_WUDGetDevAddr(u8 handle)
{
    BOOL enabled = OSDisableInterrupts();
    u8 *addr;
    if (handle < 16) {
        addr = _dev_handle_to_bda[handle];
    } else {
        addr = NULL;
    }
    OSRestoreInterrupts(enabled);
    return addr;
}

u16 _WUDGetQueuedSize(s8 handle)
{
    BOOL enabled = OSDisableInterrupts();
    u16 size;
    if (handle >= 0 && handle < 16) {
        size = _dev_handle_queue_size[handle];
    } else {
        size = 0;
    }
    OSRestoreInterrupts(enabled);
    return size;
}

u16 _WUDGetNotAckedSize(s8 handle)
{
    BOOL enabled = OSDisableInterrupts();
    u16 size;
    if (handle >= 0 && handle < 16) {
        size = _dev_handle_notack_num[handle];
    } else {
        size = 0;
    }
    OSRestoreInterrupts(enabled);
    return size;
}

u8 _WUDGetLinkNumber(void)
{
    BOOL enabled = OSDisableInterrupts();
    u8 num = _wcb.linkedNum;
    OSRestoreInterrupts(enabled);
    return num;
}
