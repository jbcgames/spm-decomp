#include <msl/stdarg.h>


typedef s32 (*USBCallback)(s32 result, void *usrdata);

typedef struct {
    void *base;
    u32 length;
} IOSIoVector;

typedef struct {
    USBCallback cb;
    void *cbArg;
    u32 pad0;
    void *clean[8];
    u32 nclean;
    u8 pad1[0x10];
    union {
        char path[0x40];
        struct {
            void *buf;
            u16 len;
        } data;
    } u;
} _usb_cb_t;

extern void OSReport(const char *msg, ...);
extern int vprintf(const char *format, va_list arg);
extern int snprintf(char *s, unsigned long n, const char *format, ...);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enable);
extern void *IPCGetBufferLo(void);
extern void *IPCGetBufferHi(void);
extern void IPCSetBufferLo(void *lo);
extern s32 iosCreateHeap(void *ptr, u32 size);
extern void *iosAllocAligned(s32 heap, u32 size, u32 align);
extern s32 iosFree(s32 heap, void *ptr);
extern s32 IOS_Open(const char *path, u32 flags);
extern s32 IOS_CloseAsync(s32 fd, USBCallback cb, void *usrdata);
extern s32 IOS_Ioctlv(s32 fd, s32 cmd, u32 readCount, u32 writeCount, IOSIoVector *vect);
extern s32 IOS_IoctlvAsync(s32 fd, s32 cmd, u32 readCount, u32 writeCount, IOSIoVector *vect, USBCallback cb, void *usrdata);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void DEBUGPrint(const char *fmt, ...);

static s32 hId = -1;
static void *lo = 0;
static void *hi = 0;
static u8 s_usb_log = 0;

void USB_Log(const char *fmt, ...);
void USB_ERR(const char *fmt, ...);
s32 IUSB_OpenLib(void);
s32 IUSB_CloseLib(void);
s32 _intBlkCtrlCb(s32 rv, void *usrdata);
s32 IUSB_OpenDeviceIds(const char *interface, u16 vid, u16 pid, s32 *fd);
s32 IUSB_CloseDeviceAsync(s32 fd, USBCallback cb, void *cbArg);
s32 __IntrBlkMsgInt(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, u32 cmd, USBCallback cb, void *cbArg, u8 async);
s32 IUSB_ReadIntrMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg);
s32 IUSB_ReadBlkMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg);
s32 IUSB_WriteBlkMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg);
s32 __CtrlMsgInt(s32 fd, u8 bmRequestType, u8 bmRequest, u16 wValue, u16 wIndex, u16 wLength, void *rpData, USBCallback cb, void *cbArg, u8 async);
s32 IUSB_WriteCtrlMsgAsync(s32 fd, u8 bmRequestType, u8 bmRequest, u16 wValue, u16 wIndex, u16 wLength, void *rpData, USBCallback cb, void *cbArg);
void *noAlloc(u32 size);
u8 noFree(void *ptr);

static inline void *__usbAlloc(u32 size) {
    void *p = iosAllocAligned(hId, size, 32);
    if (p == 0) {
        USB_ERR("iosAllocAligned(%d, %u) failed: %d\n", hId, size, p);
    }
    return p;
}

static inline void __usbFree(void *p) {
    if (p != 0) {
        s32 rv = iosFree(hId, p);
        if (rv < 0) {
            USB_ERR("iosFree(%d, 0x%x) failed: %d\n", hId, p, rv);
        }
    }
}

static inline void swap16_store(u16 *ptr, u16 val) {
    __sthbrx(val, ptr, 0);
}

void USB_Log(const char *fmt, ...) {
    va_list args;
    if (s_usb_log) {
        OSReport("USB: ");
        va_start(args, fmt);
        vprintf(fmt, args);
        va_end(args);
    }
}

void USB_ERR(const char *fmt, ...) {
    va_list args;
    if (s_usb_log) {
        OSReport("USB ERR: ");
        va_start(args, fmt);
        vprintf(fmt, args);
        va_end(args);
    }
}

s32 IUSB_OpenLib(void) {
    s32 rv = 0;
    BOOL enabled = OSDisableInterrupts();

    if (hId != -1) {
        USB_Log("Library is already initialized. Heap Id = %d\n", hId);
        goto done;
    }

    if (lo == 0) {
        lo = IPCGetBufferLo();
        hi = IPCGetBufferHi();
        USB_Log("iusb size: %d lo: %x hi: %x\n", sizeof(_usb_cb_t), lo, hi);
        if ((u8 *)lo + 0x1000 > (u8 *)hi) {
            USB_ERR("Not enough IPC arena\n");
            rv = -22;
            goto done;
        }
        IPCSetBufferLo((u8 *)lo + 0x1000);
    }

    hId = iosCreateHeap(lo, 0x1000);
    if (hId < 0) {
        USB_ERR("Not enough heaps\n");
        rv = -22;
    }

done:
    OSRestoreInterrupts(enabled);
    return rv;
}

s32 IUSB_CloseLib(void) {
    return 0;
}

s32 _intBlkCtrlCb(s32 rv, void *usrdata) {
    u32 i;
    _usb_cb_t *cb = (_usb_cb_t *)usrdata;

    USB_Log("_intrBlkCtrlCb returned: %d\n", rv);
    USB_Log("_intrBlkCtrlCb: nclean = %d\n", cb->nclean);

    if (cb->nclean != 7 && cb->nclean != 3 && cb->nclean != 0) {
        USB_ERR("__intBlkCtrlCb: got invalid nclean\n");
    } else {
        for (i = 0; i < cb->nclean; i++) {
            USB_Log("Freeing clean[%d] = %x\n", i, cb->clean[i]);
            __usbFree(cb->clean[i]);
        }
    }

    USB_Log("cb = %x cbArg = %x\n", cb->cb, cb->cbArg);
    if (cb->cb != 0) {
        cb->cb(rv, cb->cbArg);
    }

    __usbFree(cb);
    return rv;
}

s32 IUSB_OpenDeviceIds(const char *interface, u16 vid, u16 pid, s32 *fd) {
    s32 rv;
    _usb_cb_t *cb = 0;

    if (fd == 0) {
        rv = -4;
        goto done;
    }

    cb = (_usb_cb_t *)__usbAlloc(sizeof(_usb_cb_t));
    if (cb == 0) {
        USB_ERR("OpenDeviceIds: Not enough memory\n");
        rv = -22;
        goto done;
    }

    snprintf(cb->u.path, 0x40, "/dev/usb/%s/%x/%x", interface, vid, pid);
    USB_Log("OpenDevice - %s\n", cb->u.path);
    rv = IOS_Open(cb->u.path, 0);
    USB_Log("OpenDevice returned: %d\n", rv);
    *fd = rv;

done:
    __usbFree(cb);
    return rv;
}

void __deadstrip_open_close_strings(void);
void __deadstrip_open_close_strings(void) {
    USB_Log("OpenDevice\n");
    USB_ERR("OpenDeviceIdsAsync: Not enough memory\n");
    USB_Log("CloseDevice\n");
    USB_Log("CloseDevice returned: %d\n");
}

s32 IUSB_CloseDeviceAsync(s32 fd, USBCallback cb, void *cbArg) {
    s32 rv;
    _usb_cb_t *c;

    USB_Log("CloseDevice\n");
    c = (_usb_cb_t *)__usbAlloc(sizeof(_usb_cb_t));
    if (c == 0) {
        USB_ERR("CloseDeviceAsync: Not enough memory\n");
        rv = -22;
        goto done;
    }

    c->cb = cb;
    c->cbArg = cbArg;
    c->nclean = 0;
    rv = IOS_CloseAsync(fd, _intBlkCtrlCb, c);
    USB_Log("CloseDevice returned: %d\n", rv);
    if (rv < 0) {
        __usbFree(c);
    }
done:
    return rv;
}

void __deadstrip_devlist_strings(void);
void __deadstrip_devlist_strings(void) {
    USB_ERR("openDevice: Not enough memory\n");
    USB_ERR("getDeviceList: Not enough memory\n");
}

s32 __IntrBlkMsgInt(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, u32 cmd, USBCallback cb, void *cbArg, u8 async) {
    s32 rv;
    IOSIoVector *vect;
    u8 *ep;
    u16 *len;

    vect = (IOSIoVector *)__usbAlloc(0x60);
    ep = (u8 *)__usbAlloc(0x20);
    len = (u16 *)__usbAlloc(0x20);

    if (vect == 0 || ep == 0 || len == 0) {
        USB_ERR("__IntrBlkMsgInt: Not enough memory\n");
        rv = -22;
        goto cleanup;
    }

    *ep = bEndpoint;
    *len = wLength;

    vect[0].base = ep;
    vect[0].length = 1;
    vect[1].base = len;
    vect[1].length = 2;
    vect[2].base = rpData;
    vect[2].length = wLength;

    DCFlushRange(ep, 0x20);
    DCFlushRange(len, 0x20);
    DCFlushRange(vect, 0x60);

    if (async == 0) {
        rv = IOS_Ioctlv(fd, (s32)cmd, 2, 1, vect);
        USB_Log("intr/blk ioctl returned: %d\n", rv);
        goto cleanup;
    } else {
        _usb_cb_t *c = (_usb_cb_t *)__usbAlloc(sizeof(_usb_cb_t));
        if (c == 0) {
            USB_ERR("IntBlkMsgInt (async): Not enough memory\n");
            rv = -22;
            goto cleanup;
        }
        c->cb = cb;
        c->cbArg = cbArg;
        USB_Log("intrblkmsg: cb = 0x%x cbArg = 0x%x\n", c->cb, c->cbArg);
        c->nclean = 3;
        c->clean[0] = ep;
        c->clean[1] = len;
        c->clean[2] = vect;
        c->u.data.buf = rpData;
        c->u.data.len = wLength;

        rv = IOS_IoctlvAsync(fd, (s32)cmd, 2, 1, vect, _intBlkCtrlCb, c);
        if (rv >= 0) {
            goto done;
        }
        __usbFree(c);
    }

cleanup:
    __usbFree(ep);
    __usbFree(len);
    __usbFree(vect);
done:
    return rv;
}

s32 IUSB_ReadIntrMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg) {
    DCInvalidateRange(rpData, wLength);
    return __IntrBlkMsgInt(fd, bEndpoint, wLength, rpData, 2, cb, cbArg, 1);
}

s32 IUSB_ReadBlkMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg) {
    DCInvalidateRange(rpData, wLength);
    return __IntrBlkMsgInt(fd, bEndpoint, wLength, rpData, 1, cb, cbArg, 1);
}

s32 IUSB_WriteBlkMsgAsync(s32 fd, u8 bEndpoint, u16 wLength, void *rpData, USBCallback cb, void *cbArg) {
    DCFlushRange(rpData, wLength);
    return __IntrBlkMsgInt(fd, bEndpoint, wLength, rpData, 1, cb, cbArg, 1);
}

s32 __CtrlMsgInt(s32 fd, u8 bmRequestType, u8 bmRequest, u16 wValue, u16 wIndex, u16 wLength, void *rpData, USBCallback cb, void *cbArg, u8 async) {
    s32 rv;
    IOSIoVector *vect;
    u8 *reqType;
    u8 *req;
    u8 *unknown;
    u16 *val;
    u16 *idx;
    u16 *len;

    if ((rpData == 0 && wLength != 0) || ((u32)rpData & 0x1F) != 0) {
        rv = -4;
        USB_ERR("ctrlmsg: bad data buffer\n");
        goto done;
    }

    vect = (IOSIoVector *)__usbAlloc(0xE0);
    reqType = (u8 *)__usbAlloc(0x20);
    req = (u8 *)__usbAlloc(0x20);
    unknown = (u8 *)__usbAlloc(0x20);
    val = (u16 *)__usbAlloc(0x20);
    idx = (u16 *)__usbAlloc(0x20);
    len = (u16 *)__usbAlloc(0x20);

    if (reqType == 0 || req == 0 || unknown == 0 || val == 0 || idx == 0 || len == 0 || vect == 0) {
        USB_ERR("Ctrl Msg: Not enough memory\n");
        rv = -22;
        goto cleanup;
    }

    *reqType = bmRequestType;
    *req = bmRequest;
    *val = (u16)(((wValue & 0xFF) << 8) | ((wValue >> 8) & 0xFF));
    *idx = (u16)(((wIndex & 0xFF) << 8) | ((wIndex >> 8) & 0xFF));
    *len = (u16)(((wLength & 0xFF) << 8) | ((wLength >> 8) & 0xFF));
    *unknown = 0;

    vect[0].base = reqType;
    vect[0].length = 1;
    vect[1].base = req;
    vect[1].length = 1;
    vect[2].base = val;
    vect[2].length = 2;
    vect[3].base = idx;
    vect[3].length = 2;
    vect[4].base = len;
    vect[4].length = 2;
    vect[5].base = unknown;
    vect[5].length = 1;
    vect[6].base = rpData;
    vect[6].length = wLength;

    DCFlushRange(reqType, 0x20);
    DCFlushRange(req, 0x20);
    DCFlushRange(unknown, 0x20);
    DCFlushRange(val, 0x20);
    DCFlushRange(idx, 0x20);
    DCFlushRange(len, 0x20);
    DCFlushRange(vect, 0xE0);

    if (async == 0) {
        rv = IOS_Ioctlv(fd, 0, 6, 1, vect);
        goto cleanup;
    } else {
        _usb_cb_t *c = (_usb_cb_t *)__usbAlloc(sizeof(_usb_cb_t));
        if (c == 0) {
            USB_ERR("CtrlMsgInt (async): Not enough memory\n");
            rv = -22;
            goto cleanup;
        }
        c->cb = cb;
        c->cbArg = cbArg;
        USB_Log("ctrlmsgint: cb = 0x%x cbArg = 0x%x\n", c->cb, c->cbArg);
        c->nclean = 7;
        c->clean[0] = reqType;
        c->clean[1] = req;
        c->clean[2] = val;
        c->clean[3] = idx;
        c->clean[4] = len;
        c->clean[5] = unknown;
        c->clean[6] = vect;
        c->u.data.buf = rpData;
        c->u.data.len = wLength;

        rv = IOS_IoctlvAsync(fd, 0, 6, 1, vect, _intBlkCtrlCb, c);
        USB_Log("Ctrl Msg async returned: %d\n", rv);
        if (rv >= 0) {
            goto done;
        }
        __usbFree(c);
    }

cleanup:
    __usbFree(reqType);
    __usbFree(req);
    __usbFree(val);
    __usbFree(idx);
    __usbFree(len);
    __usbFree(unknown);
    __usbFree(vect);
done:
    return rv;
}

s32 IUSB_WriteCtrlMsgAsync(s32 fd, u8 bmRequestType, u8 bmRequest, u16 wValue, u16 wIndex, u16 wLength, void *rpData, USBCallback cb, void *cbArg) {
    DCFlushRange(rpData, wLength);
    return __CtrlMsgInt(fd, bmRequestType, bmRequest, wValue, wIndex, wLength, rpData, cb, cbArg, 1);
}

void *noAlloc(u32 size) {
    (void)size;
    DEBUGPrint("No Alloc: Nothing to do!!!\n");
    return 0;
}

u8 noFree(void *ptr) {
    (void)ptr;
    DEBUGPrint("No Free: Nothing to do!!!\n");
    return 0;
}
