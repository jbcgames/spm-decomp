#include <common.h>

typedef s32 (*IPCAsyncCallback)(s32 result, void *arg);

typedef struct IPCIOVector {
    void *base;
    u32 length;
} IPCIOVector;

typedef struct IPCRequest {
    u32 cmd;
    s32 ret;
    union {
        s32 fd;
        u32 req_cmd;
    };
    union {
        struct {
            const char *path;
            u32 mode;
        } open;
        struct {
            void *data;
            u32 length;
        } read;
        struct {
            void *data;
            u32 length;
        } write;
        struct {
            s32 offset;
            s32 whence;
        } seek;
        struct {
            s32 cmd;
            void *in;
            u32 inLen;
            void *out;
            u32 outLen;
        } ioctl;
        struct {
            s32 cmd;
            u32 inCount;
            u32 outCount;
            IPCIOVector *vec;
        } ioctlv;
        u32 args[5];
    };
} IPCRequest;

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

typedef struct IPCRequestEx {
    IPCRequest base;
    IPCAsyncCallback callback;
    void *callbackArg;
    s32 reboot;
    OSThreadQueue queue;
    u8 pad[0x40 - 0x34];
} IPCRequestEx;

typedef struct IPCBuffer {
    u32 head;
    u32 tail;
    u32 readIdx;
    u32 writeIdx;
    IPCRequestEx *reqs[16];
} IPCBuffer;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

extern void IPCInit(void);
extern u32 IPCReadReg(s32 index);
extern void IPCWriteReg(s32 index, u32 val);
extern void *IPCGetBufferLo(void);
extern void *IPCGetBufferHi(void);
extern void IPCSetBufferLo(void *lo);
extern s32 iosCreateHeap(void *ptr, s32 size);
extern void *iosAllocAligned(s32 heap, s32 size, s32 align);
extern s32 iosFree(s32 heap, void *ptr);
extern void DCFlushRange(const void *addr, u32 nBytes);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSWakeupThread(OSThreadQueue *queue);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void *__OSSetInterruptHandler(s16 interrupt, void (*handler)(s16, OSContext *));
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void IPCiProfInit(void);
extern void IPCiProfQueueReq(IPCRequestEx *req, s32 fd);
extern void IPCiProfAck(void);
extern void IPCiProfReply(IPCRequestEx *req, s32 fd);

#define OS_CACHED_TO_PHYSICAL(addr) ((void *)((u32)(addr) + 0x80000000))
#define OS_PHYSICAL_TO_CACHED(addr) ((void *)((u32)(addr) + 0x80000000))

static IPCBuffer __responses;
static s32 __mailboxAck = 1;
static s32 hid = -1;
static s32 __relnchFl;
static IPCRequestEx *__relnchRpc;

static u32 strnlen(const char *s, u32 maxlen);
static void IpcReplyHandler(s16 interrupt, OSContext *context);
static void IPCInterruptHandler(s16 interrupt, OSContext *context);
s32 IPCCltInit(void);
static s32 __ios_Ipc2(IPCRequestEx *req, IPCAsyncCallback cb);
s32 IOS_OpenAsync(const char *path, u32 mode, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Open(const char *path, u32 mode);
s32 IOS_CloseAsync(s32 fd, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Close(s32 fd);
s32 IOS_ReadAsync(s32 fd, void *buf, u32 len, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Read(s32 fd, void *buf, u32 len);
s32 IOS_WriteAsync(s32 fd, void *buf, u32 len, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Write(s32 fd, void *buf, u32 len);
s32 IOS_SeekAsync(s32 fd, s32 offset, s32 whence, IPCAsyncCallback cb, void *cbArg);
s32 IOS_IoctlAsync(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Ioctl(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen);
static s32 __ios_Ioctlv(IPCRequestEx *req, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec);
s32 IOS_IoctlvAsync(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec, IPCAsyncCallback cb, void *cbArg);
s32 IOS_Ioctlv(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec);
s32 IOS_IoctlvReboot(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec);

static inline u32 __ipcBufEmpty(IPCBuffer *buf) {
    u32 head = buf->head;
    u32 tail = buf->tail;
    if (tail < head) {
        return tail - head;
    }
    return (tail - head) == 0;
}

static inline u32 __ipcBufFull(IPCBuffer *buf) {
    u32 head = buf->head;
    u32 tail = buf->tail;
    if (tail < head) {
        return tail - head;
    }
    return (tail - head) >= 16;
}

static inline void __ipcSendNext(void) {
    IPCRequestEx *req;
    if (!__ipcBufEmpty(&__responses)) {
        req = __responses.reqs[__responses.readIdx];
        if (req != NULL) {
            if (req->reboot) {
                __relnchFl = 1;
                __relnchRpc = req;
                __mailboxAck--;
            }
            IPCWriteReg(0, (u32)OS_CACHED_TO_PHYSICAL(req));
            __responses.readIdx = (__responses.readIdx + 1) & 15;
            __responses.head++;
            __mailboxAck--;
            IPCWriteReg(1, (IPCReadReg(1) & 0x30) | 1);
        }
    }
}

static u32 strnlen(const char *s, u32 maxlen) {
    const u8 *p = (const u8 *)s;
    while (*p != 0 && maxlen-- != 0) {
        p++;
    }
    return (u32)(p - (const u8 *)s);
}

static inline void *ipcPhysToCached(void *p) {
    return p != NULL ? OS_PHYSICAL_TO_CACHED(p) : NULL;
}

static void IpcReplyHandler(s16 interrupt, OSContext *context) {
    u32 reg;
    IPCRequestEx *req;
    OSContext excContext;

    (void)interrupt;
    reg = IPCReadReg(2);
    if (reg == 0) {
        return;
    }

    req = (IPCRequestEx *)OS_PHYSICAL_TO_CACHED(reg);
    IPCWriteReg(1, (IPCReadReg(1) & 0x30) | 4);
    *(volatile u32 *)0xCD000030 = 0x40000000;
    DCInvalidateRange(req, 0x20);

    switch (req->base.req_cmd) {
        case 3:
            req->base.read.data = req->base.read.data != NULL ? OS_PHYSICAL_TO_CACHED(req->base.read.data) : NULL;
            if (req->base.ret > 0) {
                DCInvalidateRange(req->base.read.data, (u32)req->base.ret);
            }
            break;
        case 6:
            req->base.ioctl.out = req->base.ioctl.out != NULL ? OS_PHYSICAL_TO_CACHED(req->base.ioctl.out) : NULL;
            DCInvalidateRange(req->base.ioctl.in, req->base.ioctl.inLen);
            DCInvalidateRange(req->base.ioctl.out, req->base.ioctl.outLen);
            break;
        case 7: {
            u32 i;
            req->base.ioctlv.vec = req->base.ioctlv.vec != NULL ? (IPCIOVector *)OS_PHYSICAL_TO_CACHED(req->base.ioctlv.vec) : NULL;
            DCInvalidateRange(req->base.ioctlv.vec, (req->base.ioctlv.inCount + req->base.ioctlv.outCount) * sizeof(IPCIOVector));
            for (i = 0; i < req->base.ioctlv.inCount + req->base.ioctlv.outCount; i++) {
                req->base.ioctlv.vec[i].base = ipcPhysToCached(req->base.ioctlv.vec[i].base);
                DCInvalidateRange(req->base.ioctlv.vec[i].base, req->base.ioctlv.vec[i].length);
            }
            if (__relnchFl && __relnchRpc == req) {
                __relnchFl = 0;
                if (__mailboxAck < 1) {
                    __mailboxAck++;
                }
            }
            break;
        }
        default:
            break;
    }

    if (req->callback != NULL) {
        OSClearContext(&excContext);
        OSSetCurrentContext(&excContext);
        req->callback(req->base.ret, req->callbackArg);
        OSClearContext(&excContext);
        OSSetCurrentContext(context);
        iosFree(hid, req);
    } else {
        OSWakeupThread(&req->queue);
    }

    IPCWriteReg(1, (IPCReadReg(1) & 0x30) | 8);
    IPCiProfReply(req, req->base.fd);
}

static void IPCInterruptHandler(s16 interrupt, OSContext *context) {
    if ((IPCReadReg(1) & 0x14) == 0x14) {
        IpcReplyHandler(interrupt, context);
    }

    if ((IPCReadReg(1) & 0x22) == 0x22) {
        IPCWriteReg(1, (IPCReadReg(1) & 0x30) | 2);
        *(volatile u32 *)0xCD000030 = 0x40000000;
        if (__mailboxAck < 1) {
            __mailboxAck++;
            IPCiProfAck();
        }
        if (__mailboxAck > 0) {
            if (__relnchFl) {
                __relnchRpc->base.ret = 0;
                __relnchFl = 0;
                OSWakeupThread(&__relnchRpc->queue);
                IPCWriteReg(1, (IPCReadReg(1) & 0x30) | 8);
            }
            __ipcSendNext();
        }
    }
}

s32 IPCCltInit(void) {
    static s32 initialized;
    s32 rv = 0;
    void *lo;
    void *hi;

    if (!initialized) {
        initialized = 1;
        IPCInit();
        lo = IPCGetBufferLo();
        hi = (u8 *)lo + 0x800;
        if (hi > IPCGetBufferHi()) {
            rv = -22;
            goto out;
        }
        hid = iosCreateHeap(lo, 0x800);
        IPCSetBufferLo(hi);
        __OSSetInterruptHandler(27, IPCInterruptHandler);
        __OSUnmaskInterrupts(0x10);
        IPCWriteReg(1, 0x38);
        IPCiProfInit();
    }

out:
    return rv;
}

static s32 __ios_Ipc1(IPCRequestEx **req, u32 cmd, s32 fd, IPCAsyncCallback cb, void *cbArg) {
    s32 rv = 0;
    IPCRequestEx *r;

    if (req == NULL) {
        rv = -4;
    } else {
        *req = (IPCRequestEx *)iosAllocAligned(hid, sizeof(IPCRequestEx), 32);
        r = *req;
        if (r == NULL) {
            rv = -22;
        } else {
            r->callback = cb;
            (*req)->callbackArg = cbArg;
            (*req)->reboot = 0;
            r->base.cmd = cmd;
            r->base.fd = fd;
        }
    }
    return rv;
}

static s32 __ios_Ipc2(IPCRequestEx *req, IPCAsyncCallback cb) {
    s32 rv;
    s32 enabled;

    if (req == NULL) {
        rv = -4;
    } else {
        if (cb == NULL) {
            OSInitThreadQueue(&req->queue);
        }
        DCFlushRange(req, 0x20);
        enabled = OSDisableInterrupts();
        rv = 0;

        if (__ipcBufFull(&__responses)) {
            rv = -8;
        } else {
            __responses.reqs[__responses.writeIdx] = req;
            __responses.writeIdx = (__responses.writeIdx + 1) & 15;
            __responses.tail++;
            IPCiProfQueueReq(req, req->base.fd);
        }

        if (rv != 0) {
            OSRestoreInterrupts(enabled);
            if (cb != NULL) {
                iosFree(hid, req);
            }
            goto out;
        }

        if (__mailboxAck > 0) {
            __ipcSendNext();
        }

        if (cb == NULL) {
            OSSleepThread(&req->queue);
        }
        OSRestoreInterrupts(enabled);
        if (cb == NULL) {
            rv = req->base.ret;
        }
    }

out:
    if (req != NULL && cb == NULL) {
        iosFree(hid, req);
    }
    return rv;
}

static s32 __ios_Open(IPCRequestEx *req, const char *path, u32 mode) {
    s32 rv = 0;
    if (req == NULL) {
        rv = -4;
    } else {
        DCFlushRange(path, strnlen(path, 64) + 1);
        req->base.open.path = (const char *)OS_CACHED_TO_PHYSICAL(path);
        req->base.open.mode = mode;
    }
    return rv;
}

s32 IOS_OpenAsync(const char *path, u32 mode, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 1, 0, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Open(req, path, mode);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

s32 IOS_Open(const char *path, u32 mode) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 1, 0, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Open(req, path, mode);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}

s32 IOS_CloseAsync(s32 fd, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 2, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Ipc2(req, cb);
    }
    return rv;
}

s32 IOS_Close(s32 fd) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 2, fd, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Ipc2(req, NULL);
    }
    return rv;
}

static s32 __ios_Read(IPCRequestEx *req, void *buf, u32 len) {
    s32 rv = 0;
    if (req == NULL) {
        rv = -4;
    } else {
        DCInvalidateRange(buf, len);
        req->base.read.data = buf != NULL ? OS_CACHED_TO_PHYSICAL(buf) : NULL;
        req->base.read.length = len;
    }
    return rv;
}

s32 IOS_ReadAsync(s32 fd, void *buf, u32 len, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 3, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Read(req, buf, len);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

s32 IOS_Read(s32 fd, void *buf, u32 len) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 3, fd, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Read(req, buf, len);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}

static s32 __ios_Write(IPCRequestEx *req, void *buf, u32 len) {
    s32 rv = 0;
    if (req == NULL) {
        rv = -4;
    } else {
        req->base.write.data = buf != NULL ? OS_CACHED_TO_PHYSICAL(buf) : NULL;
        req->base.write.length = len;
        DCFlushRange(buf, len);
    }
    return rv;
}

s32 IOS_WriteAsync(s32 fd, void *buf, u32 len, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 4, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Write(req, buf, len);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

s32 IOS_Write(s32 fd, void *buf, u32 len) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 4, fd, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Write(req, buf, len);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}

static s32 __ios_Seek(IPCRequestEx *req, s32 offset, s32 whence) {
    s32 rv = 0;
    if (req == NULL) {
        rv = -4;
    } else {
        req->base.seek.offset = offset;
        req->base.seek.whence = whence;
    }
    return rv;
}

s32 IOS_SeekAsync(s32 fd, s32 offset, s32 whence, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 5, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Seek(req, offset, whence);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

static s32 __ios_Ioctl(IPCRequestEx *req, s32 cmd, void *in, u32 inLen, void *out, u32 outLen) {
    s32 rv = 0;
    if (req == NULL) {
        rv = -4;
    } else {
        req->base.ioctl.cmd = cmd;
        req->base.ioctl.out = out != NULL ? OS_CACHED_TO_PHYSICAL(out) : NULL;
        req->base.ioctl.outLen = outLen;
        req->base.ioctl.in = in != NULL ? OS_CACHED_TO_PHYSICAL(in) : NULL;
        req->base.ioctl.inLen = inLen;
        DCFlushRange(in, inLen);
        DCFlushRange(out, outLen);
    }
    return rv;
}

s32 IOS_IoctlAsync(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 6, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Ioctl(req, cmd, in, inLen, out, outLen);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

s32 IOS_Ioctl(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 6, fd, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Ioctl(req, cmd, in, inLen, out, outLen);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}

static s32 __ios_Ioctlv(IPCRequestEx *req, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec) {
    s32 rv = 0;
    u32 i;

    if (req == NULL) {
        rv = -4;
    } else {
        req->base.ioctlv.cmd = cmd;
        req->base.ioctlv.inCount = inCount;
        req->base.ioctlv.outCount = outCount;
        req->base.ioctlv.vec = vec;

        for (i = 0; i < req->base.ioctlv.outCount; i++) {
            DCFlushRange(req->base.ioctlv.vec[inCount + i].base, req->base.ioctlv.vec[inCount + i].length);
            req->base.ioctlv.vec[inCount + i].base = req->base.ioctlv.vec[inCount + i].base != NULL ? OS_CACHED_TO_PHYSICAL(req->base.ioctlv.vec[inCount + i].base) : NULL;
        }
        for (i = 0; i < req->base.ioctlv.inCount; i++) {
            DCFlushRange(req->base.ioctlv.vec[i].base, req->base.ioctlv.vec[i].length);
            req->base.ioctlv.vec[i].base = req->base.ioctlv.vec[i].base != NULL ? OS_CACHED_TO_PHYSICAL(req->base.ioctlv.vec[i].base) : NULL;
        }
        DCFlushRange(req->base.ioctlv.vec, (req->base.ioctlv.inCount + req->base.ioctlv.outCount) * sizeof(IPCIOVector));
        req->base.ioctlv.vec = vec != NULL ? (IPCIOVector *)OS_CACHED_TO_PHYSICAL(vec) : NULL;
    }
    return rv;
}

s32 IOS_IoctlvAsync(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec, IPCAsyncCallback cb, void *cbArg) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 7, fd, cb, cbArg);
    if (rv == 0) {
        rv = __ios_Ioctlv(req, cmd, inCount, outCount, vec);
        if (rv == 0) {
            rv = __ios_Ipc2(req, cb);
        }
    }
    return rv;
}

s32 IOS_Ioctlv(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 7, fd, NULL, NULL);
    if (rv == 0) {
        rv = __ios_Ioctlv(req, cmd, inCount, outCount, vec);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}

s32 IOS_IoctlvReboot(s32 fd, s32 cmd, u32 inCount, u32 outCount, IPCIOVector *vec) {
    IPCRequestEx *req;
    s32 rv;

    rv = __ios_Ipc1(&req, 7, fd, NULL, NULL);
    if (rv == 0) {
        req->reboot = 1;
        rv = __ios_Ioctlv(req, cmd, inCount, outCount, vec);
        if (rv == 0) {
            rv = __ios_Ipc2(req, NULL);
        }
    }
    return rv;
}
