#include <common.h>

typedef struct SCItem {
    u8 primBuf[8];          /* 0x00 */
    u8 primType;            /* 0x08 */
    u8 arrayType;           /* 0x09 */
    u16 pad;                /* 0x0A */
    u32 nameLen;            /* 0x0C */
    u32 dataSize;           /* 0x10 */
    u8 *name;               /* 0x14 */
    u8 *data;               /* 0x18 */
    u32 itemLen;            /* 0x1C */
} SCItem;

typedef struct SCNameAndID {
    const char *name;
    u32 id;
} SCNameAndID;

typedef void (*SCReloadCallback)(s32 result);
typedef void (*SCFlushCallback)(u32 result);
typedef void (*NANDCallback)(s32 result, void *block);

typedef struct SCControl {
    u32 threadQueue[2];         /* 0x000 */
    u8 nandFileInfo[0x8C];      /* 0x008 */
    u8 nandCmdBlock[0xB8];      /* 0x094 */
    u8 nandType;                /* 0x14C (also start of 8-byte NANDStatus) */
    u8 nandStatusPad[6];        /* 0x14D..0x152 */
    u8 nandPerm;                /* 0x153 */
    u8 nandState;               /* 0x154 */
    u8 isFileOpen;              /* 0x155 */
    u8 fileIndex;               /* 0x156 */
    u8 pad157;                  /* 0x157 */
    SCReloadCallback reloadCb;  /* 0x158 */
    s32 reloadResult;           /* 0x15C */
    const char *fileNames[2];   /* 0x160 */
    u8 *fileBufs[2];            /* 0x168 */
    u32 fileSizes[2];           /* 0x170 */
    u32 readSizes[2];           /* 0x178 */
    SCFlushCallback flushCb;    /* 0x180 */
    u32 flushResult;            /* 0x184 */
    u32 flushSize;              /* 0x188 */
} SCControl;

extern s32 NANDPrivateOpenAsync(const char *path, void *info, u8 accType, NANDCallback cb, void *block);
extern s32 NANDReadAsync(void *info, void *buf, u32 length, NANDCallback cb, void *block);
extern s32 NANDWriteAsync(void *info, const void *buf, u32 length, NANDCallback cb, void *block);
extern s32 NANDCloseAsync(void *info, NANDCallback cb, void *block);
extern s32 NANDPrivateGetTypeAsync(const char *path, u8 *type, NANDCallback cb, void *block);
extern s32 NANDPrivateGetStatusAsync(const char *path, void *status, NANDCallback cb, void *block);
extern s32 NANDPrivateDeleteAsync(const char *path, NANDCallback cb, void *block);
extern s32 NANDPrivateCreateDirAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, void *block);
extern s32 NANDPrivateCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, void *block);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enabled);
extern void OSRegisterVersion(const char *ver);
extern void OSInitThreadQueue(void *queue);
extern void OSWakeupThread(void *queue);
extern u32 OSGetConsoleType(void);
extern s32 NANDInit(void);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memmove(void *dst, const void *src, u32 n);
extern void *memset(void *dst, int c, u32 n);
extern int memcmp(const void *a, const void *b, u32 n);
extern u32 strlen(const char *s);

extern const SCNameAndID lbl_804fd698[];

void SCInit(void);
u32 SCCheckStatus(void);
#pragma dont_inline on
static s32 SCReloadConfFileAsync(u8 *buf, u32 size, void *cb);
static void OpenCallbackFromReload(s32 result, void *block);
void ReadCallbackFromReload(s32 result, void *block);
void CloseCallbackFromReload(s32 result, void *block);
void FinishFromReload(void);
void CloseCallbackFromReloadError(s32 result, void *block);
s32 ParseConfBuf(u8 *buf, u32 size);
BOOL UnpackItem(u8 *raw, SCItem *item);
void DeleteItemByID(u32 id);
BOOL CreateItemByID(u32 id, u8 type, const void *data, u32 len);
#pragma dont_inline reset
BOOL SCFindByteArrayItem(void *dst, u32 len, u32 id);
BOOL SCReplaceByteArrayItem(const void *src, u32 len, u32 id);
BOOL SCReplaceIntegerItem(const void *src, u32 id, u8 type);
BOOL SCFindU8Item(u8 *dst, u32 id);
BOOL SCFindS8Item(s8 *dst, u32 id);
BOOL SCFindU32Item(u32 *dst, u32 id);
#pragma dont_inline on
BOOL SCReplaceU8Item(u8 val, u32 id);
#pragma dont_inline reset
void __SCFlushSyncCallback(u32 result);
void SCFlushAsync(SCFlushCallback cb);
void MyNandCallback(s32 result, void *block);

static const char *__SCVersion = "<< RVL_SDK - SC \trelease build: Jan 21 2007 01:39:11 (0x4199_60831) >>";
static SCControl Control;
static u8 ConfBuf[0x4000] __attribute__((aligned(32)));
static u8 ConfBufForFlush[0x4000] __attribute__((aligned(32)));
static u8 BgJobStatus;
static const char ConfDirName[] = "/shared2/sys";
static const char ConfFileName[] = "/shared2/sys/SYSCONF";
static const char ProductInfoFileName[] = "/title/00000001/00000002/data/setting.txt";
static u32 ItemRestSize;
static u32 ItemNumTotal;
static u32 ItemIDMaxPlus1;
static u32 ItemIDOffsetTblOffset;
static u8 IsDevKit;
static u8 DirtyFlag;
static u8 Initialized;

static inline BOOL FindItemByID(u32 id, SCItem *item) {
    u8 *conf = ConfBuf;
    u16 *ofsTbl;
    u16 itemOfs;

    if (id < ItemIDMaxPlus1 && ItemIDOffsetTblOffset != 0) {
        ofsTbl = (u16 *)(conf + ItemIDOffsetTblOffset);
        itemOfs = ofsTbl[-(s32)id];
        if (itemOfs != 0) {
            return UnpackItem(conf + *(u16 *)(conf + itemOfs), item);
        }
    }
    return 0;
}

static inline void ClearConfBuf(u8 *buf, u32 size) {
    memset(buf, 0, size);
    if (size > 12) {
        memcpy(buf, "SCv0", 4);
        memcpy(buf + size - 4, "SCed", 4);
        *(u16 *)(buf + 6) = 8;
    }
}

static inline void FinishFromFlush(void) {
    SCControl *ctrl = &Control;
    SCFlushCallback cb;

    if (ctrl->flushResult != 0) {
        DirtyFlag = 1;
    }
    cb = ctrl->flushCb;
    if (cb != NULL) {
        ctrl->flushCb = NULL;
        cb(ctrl->flushResult);
        if (ctrl->threadQueue[0] != 0) {
            OSWakeupThread(&ctrl->threadQueue);
        }
    }
    BgJobStatus = (u8)ctrl->flushResult;
}

static inline void ErrorFromFlush(void) {
    SCControl *ctrl = &Control;

    ctrl->flushResult = 2;
    if (ctrl->isFileOpen) {
        ctrl->nandState = 9;
        if (NANDCloseAsync(ctrl->nandFileInfo, MyNandCallback, ctrl->nandCmdBlock) == 0) {
            return;
        }
    }
    FinishFromFlush();
}

void SCInit(void) {
    BOOL enabled = OSDisableInterrupts();
    if (Initialized) {
        OSRestoreInterrupts(enabled);
        return;
    }
    Initialized = 1;
    BgJobStatus = 1;
    OSRestoreInterrupts(enabled);

    OSRegisterVersion(__SCVersion);
    OSInitThreadQueue(&Control.threadQueue);
    if ((OSGetConsoleType() & 0x10000000) != 0) {
        IsDevKit = 1;
    }
    if (NANDInit() != 0 || SCReloadConfFileAsync(ConfBuf, 0x4000, NULL) != 0) {
        BgJobStatus = 2;
    }
}

u32 SCCheckStatus(void) {
    BOOL enabled;
    u32 status;

    enabled = OSDisableInterrupts();
    status = BgJobStatus;
    if (status == 3) {
        BgJobStatus = 1;
        OSRestoreInterrupts(enabled);

        if (ParseConfBuf(Control.fileBufs[0], Control.readSizes[0]) == 0) {
            enabled = OSDisableInterrupts();
            if (ConfBuf != Control.fileBufs[0]) {
                memcpy(ConfBuf, Control.fileBufs[0], 0x4000);
            }
            DirtyFlag = 0;
            OSRestoreInterrupts(enabled);
        } else {
            enabled = OSDisableInterrupts();
            ClearConfBuf(Control.fileBufs[0], 0x4000);
            DirtyFlag = 0;
            OSRestoreInterrupts(enabled);
        }
        status = 0;
        BgJobStatus = 0;
    } else {
        OSRestoreInterrupts(enabled);
    }
    return status;
}

static inline void ErrorFromReload(s32 result) {
    if (Control.fileIndex == 0) {
        Control.reloadResult = result;
    }
    Control.readSizes[Control.fileIndex] = 0;
    if (Control.isFileOpen) {
        if (NANDCloseAsync(Control.nandFileInfo, CloseCallbackFromReloadError, Control.nandCmdBlock) == 0) {
            return;
        }
    }
    FinishFromReload();
}

static s32 SCReloadConfFileAsync(u8 *buf, u32 size, void *cb) {
    if (size < 0x4000) {
        return -128;
    }
    Control.reloadCb = (SCReloadCallback)cb;
    BgJobStatus = 1;
    Control.reloadResult = 0;
    Control.fileIndex = 0;
    Control.readSizes[0] = 0;
    Control.readSizes[1] = 0;
    Control.fileNames[0] = ConfFileName;
    Control.fileNames[1] = ProductInfoFileName;
    Control.fileBufs[0] = buf;
    Control.fileBufs[1] = (u8 *)0x80003800;
    Control.fileSizes[0] = 0x4000;
    Control.fileSizes[1] = 0x100;
    ClearConfBuf(buf, 0x4000);
    ItemIDOffsetTblOffset = 0;
    ItemNumTotal = 0;
    ItemRestSize = 0;
    Control.isFileOpen = 0;
    return NANDPrivateOpenAsync(Control.fileNames[Control.fileIndex], Control.nandFileInfo, 1, OpenCallbackFromReload, Control.nandCmdBlock);
}

static void OpenCallbackFromReload(s32 result, void *block) {
    (void)block;
    if (result == 0) {
        Control.isFileOpen = 1;
        if (NANDReadAsync(Control.nandFileInfo, Control.fileBufs[Control.fileIndex], Control.fileSizes[Control.fileIndex], ReadCallbackFromReload, Control.nandCmdBlock) == 0) {
            return;
        }
    }
    ErrorFromReload(result);
}

void ReadCallbackFromReload(s32 result, void *block) {
    (void)block;
    if ((u32)result == Control.fileSizes[Control.fileIndex]) {
        Control.readSizes[Control.fileIndex] = (u32)result;
        Control.isFileOpen = 0;
        if (NANDCloseAsync(Control.nandFileInfo, CloseCallbackFromReload, Control.nandCmdBlock) == 0) {
            return;
        }
    }
    ErrorFromReload((result == 0) ? -128 : result);
}

void CloseCallbackFromReload(s32 result, void *block) {
    (void)block;
    if (result == 0) {
        FinishFromReload();
        return;
    }
    ErrorFromReload(result);
}

void FinishFromReload(void) {
    u32 status;

retry:
    Control.fileIndex++;
    if (Control.fileIndex < 2) {
        Control.isFileOpen = 0;
        if (NANDPrivateOpenAsync(Control.fileNames[Control.fileIndex], Control.nandFileInfo, 1, OpenCallbackFromReload, Control.nandCmdBlock) == 0) {
            return;
        }
        goto retry;
    }

    switch (Control.reloadResult) {
        case 0:
            status = 3;
            break;
        case -12:
        default:
            ClearConfBuf(Control.fileBufs[0], 0x4000);
            Control.readSizes[0] = Control.fileSizes[0];
            status = 3;
            break;
    }

    *(u8 *)0x800038FF = 0;
    if (Control.reloadCb != NULL) {
        Control.reloadCb(Control.reloadResult);
        Control.reloadCb = NULL;
    }
    BgJobStatus = (u8)status;
}

void CloseCallbackFromReloadError(s32 result, void *block) {
    (void)result;
    (void)block;
    FinishFromReload();
}

#pragma dont_inline on

static inline BOOL ReadU16(u8 *p, u8 *end, u32 *out) {
    if (p + 2 > end) {
        return 0;
    }
    *out = (u32)((p[0] << 8) | p[1]);
    return 1;
}

s32 ParseConfBuf(u8 *buf, u32 size) {
    u8 *end;
    u32 numItems;
    u16 *ofsTbl;
    u32 itemOfs;
    const SCNameAndID *entry = lbl_804fd698;
    u16 *curOfs;
    u32 i;
    u32 diff;
    SCItem item;
    u32 restSize;
    u8 *idTblTop;
    u16 *idTbl;
    const SCNameAndID *entryEnd;

    if (size < 12 || size > 0x4000) {
        goto error;
    }

    ItemIDMaxPlus1 = 0x23;
    end = buf + size - 4;
    if (memcmp(buf, "SCv0", 4) != 0) {
        goto error;
    }
    if (memcmp(end, "SCed", 4) != 0) {
        goto error;
    }
    if (size < 0x4000) {
        diff = 0x4000 - size;
        memset(end, 0, diff);
        end += diff;
        memcpy(end, "SCed", 4);
    }

    if (!ReadU16(buf + 4, end, &numItems)) {
        goto error;
    }

    ofsTbl = (u16 *)(buf + 6);
    curOfs = ofsTbl;
    itemOfs = (u32)((u8 *)(ofsTbl + numItems) + 2 - buf);
    for (i = 0; i < numItems; i++) {
        if (itemOfs > size) {
            goto error;
        }
        if ((u32)((u8 *)curOfs - buf) > size) {
            goto error;
        }
        if (itemOfs != *curOfs) {
            goto error;
        }
        if (!UnpackItem(buf + itemOfs, &item)) {
            goto error;
        }
        curOfs++;
        itemOfs += item.itemLen;
    }

    if (itemOfs > size) {
        goto error;
    }
    if (itemOfs != ofsTbl[i]) {
        goto error;
    }

    idTblTop = end - 0x44;
    if (buf + itemOfs > idTblTop) {
        goto error;
    }

    restSize = (u32)(idTblTop - (buf + itemOfs));
    memset(idTblTop, 0, (u32)(end - idTblTop));

    idTbl = (u16 *)(end - 2);
    entryEnd = entry + ItemIDMaxPlus1;
    {
        const char *name;
        while (entry < entryEnd && (name = entry->name) != NULL) {
            u32 nameLen = strlen(name);
            curOfs = ofsTbl;
            for (i = 0; i < numItems; i++) {
                u8 *p = buf + *curOfs;
                if (nameLen == (u32)((p[0] & 0x1F) + 1) && memcmp(name, p + 1, nameLen) == 0) {
                    idTbl[-(s32)entry->id] = (u16)((u8 *)&ofsTbl[i] - buf);
                    break;
                }
                curOfs++;
            }
            entry++;
        }
    }

    ItemNumTotal = numItems;
    ItemIDOffsetTblOffset = (u32)((u8 *)idTbl - buf);
    ItemRestSize = restSize;
    return 0;

error:
    return 2;
}

BOOL UnpackItem(u8 *raw, SCItem *item) {
    u8 tag;
    u8 type;
    u8 *p;

    memset(item, 0, sizeof(SCItem));
    tag = raw[0];
    item->name = raw + 1;
    item->nameLen = (u32)((tag & 0x1F) + 1);
    type = (u8)(tag & 0xE0);
    p = raw + item->nameLen + 1;
    item->data = p;

    switch (type) {
        case 0x60:
        case 0xE0:
            item->dataSize = 1;
            break;
        case 0x80:
            item->dataSize = 2;
            break;
        case 0xA0:
            item->dataSize = 4;
            break;
        case 0xC0:
            item->dataSize = 8;
            break;
        case 0x40:
            item->dataSize = (u32)(p[0] + 1);
            item->data = p + 1;
            item->itemLen += 1;
            break;
        case 0x20:
            item->dataSize = (u32)(((p[0] << 8) | p[1]) + 1);
            item->data = p + 2;
            item->itemLen += 2;
            break;
        default:
            goto done;
    }

    if (type == 0x40 || type == 0x20) {
        item->arrayType = 0x40;
    } else {
        item->primType = type;
        memcpy(item->primBuf, item->data, item->dataSize);
    }
    item->itemLen += item->nameLen + item->dataSize + 1;

done:
    return item->dataSize != 0;
}

void DeleteItemByID(u32 id) {
    u8 *conf = ConfBuf;
    u16 *idTbl;
    u16 ofsEntry;
    u16 *ofsTbl;
    u16 *entryPtr;
    u16 *endPtr;
    u16 itemStart;
    u16 itemEnd;
    u16 totalEnd;
    u32 delSize;
    u16 *p;
    u32 i;

    if (id < ItemIDMaxPlus1 && ItemIDOffsetTblOffset != 0) {
        idTbl = (u16 *)(conf + ItemIDOffsetTblOffset);
        ofsEntry = idTbl[-(s32)id];
        if (ofsEntry != 0 && ItemNumTotal != 0) {
            entryPtr = (u16 *)(conf + ofsEntry);
            ofsTbl = (u16 *)(conf + 6);
            endPtr = ofsTbl + ItemNumTotal;
            itemStart = *(u16 *)(conf + ofsEntry);
            itemEnd = entryPtr[1];
            totalEnd = *endPtr;
            delSize = (u32)(itemEnd - itemStart) + 2;

            memmove(entryPtr, (u8 *)entryPtr + 2, (u32)(itemStart - (ofsEntry + 2)));

            for (p = endPtr - 1; p >= ofsTbl; p--) {
                if (p < entryPtr) {
                    *p = (u16)(*p - 2);
                } else {
                    *p = (u16)(*p - delSize);
                }
            }

            {
                u16 newPos = *entryPtr;
                memmove(conf + newPos, conf + newPos + delSize, (u32)(totalEnd - (newPos + delSize)));
                memset(conf + totalEnd - delSize, 0, delSize);
            }

            for (i = 0; i < ItemIDMaxPlus1; i++) {
                u16 v = idTbl[-(s32)i];
                if (v >= ofsEntry) {
                    if (v > ofsEntry) {
                        idTbl[-(s32)i] = (u16)(v - 2);
                    } else {
                        idTbl[-(s32)i] = 0;
                    }
                }
            }

            ItemRestSize += delSize;
            ItemNumTotal--;
            DirtyFlag = 1;
            *(u16 *)(conf + 4) = (u16)ItemNumTotal;
        }
    }
}

BOOL CreateItemByID(u32 id, u8 type, const void *data, u32 len) {
    u8 *conf = ConfBuf;
    const SCNameAndID *entry = lbl_804fd698;
    u32 nameLen;
    u32 itemSize = 1;
    const char *name;
    u16 *ofsTbl;
    u16 *endPtr;
    u8 *dst;

    if (id >= ItemIDMaxPlus1 || data == (void *)0 || ItemNumTotal >= 0xFFFF || ItemIDOffsetTblOffset == 0) {
        goto error;
    }

    switch (type) {
        case 0x60:
        case 0xE0:
            len = 1;
            break;
        case 0x80:
            len = 2;
            break;
        case 0xA0:
            len = 4;
            break;
        case 0xC0:
            len = 8;
            break;
        case 0x40:
            if (len == 0 || len > 0x10000) {
                goto error;
            }
            if (len > 0x100) {
                type = 0x20;
                itemSize = 3;
            } else {
                itemSize = 2;
            }
            break;
        default:
            goto error;
    }

    itemSize += len;

    while ((name = entry->name) != (const char *)0) {
        if ((s32)entry->id == (s32)id) {
            break;
        }
        entry++;
    }
    if (name == (const char *)0) {
        goto error;
    }

    nameLen = strlen(name);
    if (nameLen > 0x20) {
        goto error;
    }

    itemSize += nameLen;
    if (ItemRestSize < itemSize + 2) {
        goto error;
    }

    ofsTbl = (u16 *)(conf + 6);
    endPtr = ofsTbl + ItemNumTotal;
    {
        u16 firstOfs = *ofsTbl;
        u8 *srcPtr = conf + firstOfs;
        memmove(srcPtr + 2, srcPtr, (u32)(*endPtr - firstOfs));
    }

    do {
        *ofsTbl = (u16)(*ofsTbl + 2);
        ofsTbl++;
    } while (ofsTbl <= endPtr);

    dst = conf + *endPtr;
    *dst = (u8)(type | (nameLen - 1));
    memcpy(dst + 1, name, nameLen);
    dst += nameLen + 1;

    if (type == 0x40) {
        *dst = (u8)(len - 1);
        dst += 1;
    } else if (type == 0x20) {
        u32 l = len - 1;
        dst[0] = (u8)(l >> 8);
        dst[1] = (u8)l;
        dst += 2;
    }

    memcpy(dst, data, len);

    ((u16 *)(conf + ItemIDOffsetTblOffset))[-(s32)id] = (u16)((u8 *)endPtr - conf);
    DirtyFlag = 1;
    ItemNumTotal++;
    endPtr[1] = (u16)(*endPtr + itemSize);
    ItemRestSize -= itemSize + 2;
    *(u16 *)(conf + 4) = (u16)ItemNumTotal;
    return 1;

error:
    return 0;
}

#pragma dont_inline reset

BOOL SCFindByteArrayItem(void *dst, u32 len, u32 id) {
    SCItem item;
    BOOL found = 0;
    BOOL enabled = OSDisableInterrupts();

    if (dst != (void *)0 && FindItemByID(id, &item) && item.arrayType != 0 && item.dataSize == len) {
        memcpy(dst, item.data, len);
        found = 1;
    }

    OSRestoreInterrupts(enabled);
    return found;
}

BOOL SCReplaceByteArrayItem(const void *src, u32 len, u32 id) {
    SCItem item;
    BOOL result = 0;
    BOOL enabled = OSDisableInterrupts();

    if (src != (void *)0) {
        if (FindItemByID(id, &item)) {
            if (item.arrayType != 0 && item.dataSize == len) {
                if (memcmp(item.data, src, len) != 0) {
                    memcpy(item.data, src, len);
                    DirtyFlag = 1;
                }
                result = 1;
                goto exit;
            }
            DeleteItemByID(id);
        }
        result = CreateItemByID(id, 0x40, src, len);
    }

exit:
    OSRestoreInterrupts(enabled);
    return result;
}

BOOL SCReplaceIntegerItem(const void *src, u32 id, u8 type) {
    SCItem item;
    BOOL result;
    BOOL enabled = OSDisableInterrupts();

    if (FindItemByID(id, &item)) {
        if (item.primType == type) {
            if (memcmp(item.data, src, item.dataSize) != 0) {
                memcpy(item.data, src, item.dataSize);
                DirtyFlag = 1;
            }
            result = 1;
            goto exit;
        }
        DeleteItemByID(id);
    }
    result = CreateItemByID(id, type, src, 0);

exit:
    OSRestoreInterrupts(enabled);
    return result;
}

BOOL SCFindU8Item(u8 *dst, u32 id) {
    SCItem item;
    BOOL enabled;
    BOOL found = 0;
    enabled = OSDisableInterrupts();

    if (FindItemByID(id, &item) && item.primType == 0x60) {
        memcpy(dst, item.data, item.dataSize);
        found = 1;
    }

    OSRestoreInterrupts(enabled);
    return found;
}

BOOL SCFindS8Item(s8 *dst, u32 id) {
    SCItem item;
    BOOL enabled;
    BOOL found = 0;
    enabled = OSDisableInterrupts();

    if (FindItemByID(id, &item) && item.primType == 0x60) {
        memcpy(dst, item.data, item.dataSize);
        found = 1;
    }

    OSRestoreInterrupts(enabled);
    return found;
}

BOOL SCFindU32Item(u32 *dst, u32 id) {
    SCItem item;
    BOOL enabled;
    BOOL found = 0;
    enabled = OSDisableInterrupts();

    if (FindItemByID(id, &item) && item.primType == 0xA0) {
        memcpy(dst, item.data, item.dataSize);
        found = 1;
    }

    OSRestoreInterrupts(enabled);
    return found;
}

#pragma dont_inline on
BOOL SCReplaceU8Item(u8 val, u32 id) {
    return SCReplaceIntegerItem(&val, id, 0x60);
}
#pragma dont_inline reset

void __SCFlushSyncCallback(u32 result) {
    (void)result;
    OSWakeupThread(&Control.threadQueue);
}

void SCFlushAsync(SCFlushCallback cb) {
    SCControl *ctrl = &Control;
    BOOL enabled;
    u8 status;

    enabled = OSDisableInterrupts();
    status = BgJobStatus;
    if (status == 0) {
        BgJobStatus = 1;
        if (cb == NULL) {
            cb = __SCFlushSyncCallback;
        }
        ctrl->flushCb = cb;
        ctrl->flushResult = 0;
        ctrl->isFileOpen = 0;
        ctrl->flushSize = 0x4000;

        if (!DirtyFlag) {
            OSRestoreInterrupts(enabled);
            FinishFromFlush();
            return;
        }

        DirtyFlag = 0;
        memcpy(ConfBufForFlush, ConfBuf, 0x4000);
        OSRestoreInterrupts(enabled);

        ctrl->nandState = 0;
        if (NANDPrivateGetTypeAsync(ConfFileName, &ctrl->nandType, MyNandCallback, ctrl->nandCmdBlock) != 0) {
            ErrorFromFlush();
        }
    } else {
        if (cb != NULL) {
            cb((status == 1) ? 1u : 2u);
        }
        OSRestoreInterrupts(enabled);
    }
}

void MyNandCallback(s32 result, void *block) {
    SCControl *ctrl = &Control;
    (void)block;

    switch (ctrl->nandState) {
        case 0:
            if (result == 0 && ctrl->nandType == 1) {
                ctrl->nandState = 1;
                if (NANDPrivateGetStatusAsync(ConfFileName, &ctrl->nandType, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                    goto error;
                }
                return;
            }
            goto delete_file;

        case 1:
            if (result == 0 && ctrl->nandPerm == 0x3F) {
                goto open_file;
            }
        delete_file:
            ctrl->nandState = 2;
            if (NANDPrivateDeleteAsync(ConfFileName, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 2:
            ctrl->nandState = 3;
            if (NANDPrivateGetTypeAsync(ConfDirName, &ctrl->nandType, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 3:
            if (result == 0 && ctrl->nandType == 2) {
                goto create_file;
            }
            ctrl->nandState = 4;
            if (NANDPrivateCreateDirAsync(ConfDirName, 0x3F, 0, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 4:
        create_file:
            ctrl->nandState = 5;
            if (NANDPrivateCreateAsync(ConfFileName, 0x3F, 0, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 5:
        open_file:
            ctrl->nandState = 6;
            if (NANDPrivateOpenAsync(ConfFileName, ctrl->nandFileInfo, 2, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 6:
            if (result != 0) {
                goto error;
            }
            ctrl->isFileOpen = 1;
            ctrl->nandState = 7;
            if (NANDWriteAsync(ctrl->nandFileInfo, ConfBufForFlush, ctrl->flushSize, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 7:
            if ((u32)result != ctrl->flushSize) {
                goto error;
            }
            ctrl->isFileOpen = 0;
            ctrl->nandState = 8;
            if (NANDCloseAsync(ctrl->nandFileInfo, MyNandCallback, ctrl->nandCmdBlock) != 0) {
                goto error;
            }
            return;

        case 8:
            if (result != 0) {
                goto error;
            }
            FinishFromFlush();
            return;

        case 9:
            goto finish;

        default:
            return;
    }

error:
    Control.flushResult = 2;
    if (Control.isFileOpen) {
        Control.nandState = 9;
        if (NANDCloseAsync(Control.nandFileInfo, MyNandCallback, Control.nandCmdBlock) == 0) {
            return;
        }
    }
finish:
    FinishFromFlush();
}
