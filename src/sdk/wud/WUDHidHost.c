#include <common.h>

typedef void (*WUDHidRecvCallback)(u8 devHandle, u8 *pReport, u16 len);
typedef void (*WUDHidConnCallback)(u8 devHandle, u8 isOpen);

typedef struct WUDDevInfo {
    u8 pad00[0x40];
    u8 devAddr[6];
    u8 pad46[0x10];
    u8 devHandle;
    u8 pad57[2];
    u8 status;
    u8 pad5a;
    u8 UNK_0x5B;
} WUDDevInfo;

typedef struct WUDControlBlock {
    u8 pad00[0x0c];
    u8 syncState;
    u8 pad0d[0x6d7];
    u8 connectedNum;
    u8 linkedNum;
    u8 pad6e6[6];
    WUDHidRecvCallback hidRecvCB;
    WUDHidConnCallback hidConnCB;
    u8 pad6f4[0x4c];
    u32 hhFlags;
    u16 bufferStatus0;
    u16 bufferStatus1;
} WUDControlBlock;

typedef struct tBTA_HH_CONN {
    u8 bda[6];
    u8 status;
    u8 handle;
} tBTA_HH_CONN;

typedef struct tBTA_HH_CBDATA {
    u8 status;
    u8 handle;
} tBTA_HH_CBDATA;

typedef struct tBTA_HH_QUEUE_INFO_ENTRY {
    u8 handle;
    u8 pad;
    u16 queueSize;
    u16 notAckNum;
} tBTA_HH_QUEUE_INFO_ENTRY;

typedef struct tBTA_HH_QUEUE_INFO {
    u16 status0;
    u16 status1;
    u16 num;
    tBTA_HH_QUEUE_INFO_ENTRY info[16];
} tBTA_HH_QUEUE_INFO;

extern WUDControlBlock _wcb;
extern WUDDevInfo _work;
extern u8 *_dev_handle_to_bda[16];
extern u16 _dev_handle_queue_size[16];
extern u16 _dev_handle_notack_num[16];

extern void WUD_DEBUGPrint(const char *fmt, ...);
extern void OSReport(const char *fmt, ...);
extern int memcmp(const void *s1, const void *s2, u32 n);
extern WUDDevInfo *WUDiGetDevInfo(u8 *bda);
extern void WUDiRemoveDevice(u8 *bda);
extern void WUDiMoveTopSmpDevInfoPtr(WUDDevInfo *pInfo);
extern void WUDiMoveTopStdDevInfoPtr(WUDDevInfo *pInfo);
extern void WUDiMoveTopOfDisconnectedSmpDevice(WUDDevInfo *pInfo);
extern void WUDiMoveTopOfDisconnectedStdDevice(WUDDevInfo *pInfo);
extern void WUDSetSniffMode(u8 *bda, s32 interval);

void WUDHidHostCallback(u8 event, void *pData);
void bta_hh_co_data(u8 devHandle, u8 *pReport, u16 len, u8 mode, u8 subClass, u8 appId);
void bta_hh_co_open(u8 devHandle, u8 subClass, u16 attrMask, u8 appId);
void bta_hh_co_close(u8 devHandle, u8 appId);
BOOL bta_dm_co_get_compress_memory(u8 id, u8 **memory_p, u32 *memory_size);

void WUDHidHostCallback(u8 event, void *pData)
{
    WUDControlBlock *pWcb = &_wcb;
    WUDDevInfo *pInfo;
    tBTA_HH_CONN *pConn;
    tBTA_HH_CBDATA *pCbData;
    tBTA_HH_QUEUE_INFO *pQueueInfo;
    s32 i;

    switch (event) {
    case 0:
        WUD_DEBUGPrint("BTA_HH_ENABLE_EVT\n");
        pWcb->hhFlags |= 1;
        break;
    case 1:
        WUD_DEBUGPrint("BTA_HH_DISABLE_EVT\n");
        break;
    case 2:
        WUD_DEBUGPrint("BTA_HH_OPEN_EVT\n");
        pConn = (tBTA_HH_CONN *)pData;
        WUD_DEBUGPrint("handle: %d, addr: %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pConn->handle,
                       pConn->bda[0], pConn->bda[1], pConn->bda[2],
                       pConn->bda[3], pConn->bda[4], pConn->bda[5]);
        if (pConn->status == 0) {
            pInfo = &_work;
            if (memcmp(pInfo->devAddr, pConn->bda, 6) != 0) {
                pInfo = WUDiGetDevInfo(pConn->bda);
            }
            switch (pInfo->status) {
            case 12:
                pWcb->syncState = 18;
                break;
            case 2:
                pWcb->syncState = 23;
                break;
            }
            pInfo->status = 8;
            pInfo->devHandle = pConn->handle;
            pWcb->connectedNum++;
            pInfo = WUDiGetDevInfo(pConn->bda);
            if (pInfo == NULL) {
                pInfo = &_work;
            }
            _dev_handle_to_bda[pConn->handle] = pInfo->devAddr;
            _dev_handle_queue_size[pConn->handle] = 0;
            _dev_handle_notack_num[pConn->handle] = 0;
            if (pInfo->UNK_0x5B == 3 || pInfo->UNK_0x5B == 1) {
                WUDiMoveTopSmpDevInfoPtr(pInfo);
            } else {
                WUDiMoveTopStdDevInfoPtr(pInfo);
            }
            WUDSetSniffMode(pInfo->devAddr, 8);
            if (pWcb->hidConnCB != NULL) {
                pWcb->hidConnCB(pConn->handle, 1);
            }
        } else {
            WUD_DEBUGPrint("error code: %d\n", pConn->status);
            if (memcmp(pConn->bda, _work.devAddr, 6) == 0 && pWcb->syncState != 0) {
                if (_work.status == 2) {
                    if (WUDiGetDevInfo(pConn->bda) != NULL && pConn->status == 12) {
                        WUDiRemoveDevice(pConn->bda);
                        pWcb->linkedNum--;
                    }
                    pWcb->syncState = 0xff;
                }
            }
        }
        break;
    case 3:
        WUD_DEBUGPrint("BTA_HH_CLOSE_EVT\n");
        pCbData = (tBTA_HH_CBDATA *)pData;
        pWcb->connectedNum--;
        WUD_DEBUGPrint("device handle : %d   status = %d\n", pCbData->handle, pCbData->status);
        pInfo = WUDiGetDevInfo(_dev_handle_to_bda[pCbData->handle]);
        if (pInfo != NULL) {
            if (pInfo->UNK_0x5B == 3 || pInfo->UNK_0x5B == 1) {
                WUDiMoveTopOfDisconnectedSmpDevice(pInfo);
            } else {
                WUDiMoveTopOfDisconnectedStdDevice(pInfo);
            }
        }
        _dev_handle_to_bda[pCbData->handle] = NULL;
        _dev_handle_queue_size[pCbData->handle] = 0;
        _dev_handle_notack_num[pCbData->handle] = 0;
        if (pWcb->hidConnCB != NULL) {
            pWcb->hidConnCB(pCbData->handle, 0);
        }
        break;
    case 5:
        WUD_DEBUGPrint("BTA_HH_SET_RPT_EVT\n");
        break;
    case 4:
        WUD_DEBUGPrint("BTA_HH_GET_RPT_EVT\n");
        break;
    case 7:
        WUD_DEBUGPrint("BTA_HH_SET_PROTO_EVT\n");
        break;
    case 6:
        WUD_DEBUGPrint("BTA_HH_GET_PROTO_EVT\n");
        break;
    case 9:
        WUD_DEBUGPrint("BTA_HH_SET_IDLE_EVT\n");
        break;
    case 8:
        WUD_DEBUGPrint("BTA_HH_GET_IDLE_EVT\n");
        break;
    case 10:
        WUD_DEBUGPrint("BTA_HH_GET_DCSP_EVT\n");
        break;
    case 11:
        WUD_DEBUGPrint("BTA_HH_ADD_DEV_EVT\n");
        pConn = (tBTA_HH_CONN *)pData;
        WUD_DEBUGPrint("result: %d, handle: %d, addr: %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pConn->status, pConn->handle,
                       pConn->bda[0], pConn->bda[1], pConn->bda[2],
                       pConn->bda[3], pConn->bda[4], pConn->bda[5]);
        pInfo = WUDiGetDevInfo(pConn->bda);
        pInfo->devHandle = pConn->handle;
        break;
    case 12:
        WUD_DEBUGPrint("BTA_HH_RMV_DEV_EVT\n");
        pConn = (tBTA_HH_CONN *)pData;
        WUD_DEBUGPrint("result: %d, handle: %d, addr: %02x:%02x:%02x:%02x:%02x:%02x\n",
                       pConn->status, pConn->handle,
                       pConn->bda[0], pConn->bda[1], pConn->bda[2],
                       pConn->bda[3], pConn->bda[4], pConn->bda[5]);
        break;
    case 13:
        WUD_DEBUGPrint("BTA_HH_VS_UNPLUG_EVT\n");
        break;
    case 15:
        pQueueInfo = (tBTA_HH_QUEUE_INFO *)pData;
        pWcb->bufferStatus0 = pQueueInfo->status0;
        pWcb->bufferStatus1 = pQueueInfo->status1;
        if (pWcb->linkedNum < pQueueInfo->num) {
            OSReport("WARNING: link num count is modified.\n");
            pWcb->linkedNum = (u8)pQueueInfo->num;
        }
        for (i = 0; i < pQueueInfo->num; i++) {
            if (pQueueInfo->info[i].handle < 16) {
                _dev_handle_queue_size[pQueueInfo->info[i].handle] = pQueueInfo->info[i].queueSize;
                _dev_handle_notack_num[pQueueInfo->info[i].handle] = pQueueInfo->info[i].notAckNum;
            }
        }
        break;
    }
}

void bta_hh_co_data(u8 devHandle, u8 *pReport, u16 len, u8 mode, u8 subClass, u8 appId)
{
    WUDControlBlock *pWcb = &_wcb;
    (void)mode;
    (void)subClass;

    if (appId == 3) {
        if (pWcb->hidRecvCB != NULL) {
            pWcb->hidRecvCB(devHandle, pReport, len);
        }
    } else {
        WUD_DEBUGPrint("Invalid app_id [%d]\n", appId);
    }
}

void bta_hh_co_open(u8 devHandle, u8 subClass, u16 attrMask, u8 appId)
{
    (void)devHandle;
    (void)subClass;
    (void)attrMask;
    (void)appId;
    WUD_DEBUGPrint("bta_hh_co_open()\n");
}

void bta_hh_co_close(u8 devHandle, u8 appId)
{
    (void)devHandle;
    (void)appId;
    WUD_DEBUGPrint("bta_hh_co_close()\n");
}

BOOL bta_dm_co_get_compress_memory(u8 id, u8 **memory_p, u32 *memory_size)
{
    (void)id;
    (void)memory_p;
    (void)memory_size;
    return 0;
}
