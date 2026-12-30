#include <common.h>

typedef struct CircleBuffer {
    u8* mStartPtr;
    u8* mEndPtr;
    u8* mBuffer;
    u32 mSize;
    u32 mBytesToRead;
    u32 mBytesToWrite;
    u32 mSection;
} CircleBuffer;

extern void DBInitComm(volatile u8** a, void* b);
extern void DBInitInterrupts(void);
extern int DBQueryData(void);
extern int DBRead(void* data, int size);
extern int DBWrite(const void* data, int size);
extern void DBOpen(void);
extern void DBClose(void);

extern void CircleBufferInitialize(CircleBuffer* cb, u8* buf, u32 size);
extern int CircleBufferWriteBytes(CircleBuffer* cb, u8* buf, u32 size);
extern int CircleBufferReadBytes(CircleBuffer* cb, u8* buf, u32 size);
extern u32 CBGetBytesAvailableForRead(CircleBuffer* cb);

static u8 gRecvBuf[0x500];
static CircleBuffer gRecvCB;
static int gIsInitialized;

int gdev_cc_initinterrupts(void) {
    DBInitInterrupts();
    return 0;
}

int gdev_cc_peek(void) {
    int poll;
    u8 buff[0x500];

    poll = DBQueryData();
    if (poll <= 0) {
        return 0;
    }

    if (DBRead(buff, poll) == 0) {
        CircleBufferWriteBytes(&gRecvCB, buff, poll);
    } else {
        return -0x2719;
    }

    return poll;
}

int gdev_cc_post_stop(void) {
    DBOpen();
    return 0;
}

int gdev_cc_pre_continue(void) {
    DBClose();
    return 0;
}

int gdev_cc_write(const u8* bytes, int length) {
    int exi2Len;
    int n_copy;
    u32 hexcopy;

    hexcopy = (u32)bytes;
    n_copy = length;

    if (gIsInitialized == 0) {
        return -0x2711;
    }

    while (n_copy > 0) {
        exi2Len = DBWrite((const void*)hexcopy, n_copy);
        if (exi2Len == 0) {
            break;
        }
        hexcopy += exi2Len;
        n_copy -= exi2Len;
    }

    return 0;
}

int gdev_cc_read(u8* data, int size) {
    u8 buff[0x500];
    u32 p2;
    int poll;
    u32 n;

    p2 = 0;
    if (gIsInitialized == 0) {
        return -0x2711;
    }

    n = size;
    while (CBGetBytesAvailableForRead(&gRecvCB) < n) {
        p2 = 0;
        poll = DBQueryData();
        if (poll != 0) {
            p2 = DBRead(buff, n);
            if (p2 == 0) {
                CircleBufferWriteBytes(&gRecvCB, buff, poll);
            }
        }
    }

    if (p2 == 0) {
        CircleBufferReadBytes(&gRecvCB, data, n);
    }

    return p2;
}

int gdev_cc_close(void) {
    return 0;
}

int gdev_cc_open(void) {
    if (gIsInitialized != 0) {
        return -0x2715;
    }
    gIsInitialized = 1;
    return 0;
}

int gdev_cc_shutdown(void) {
    return 0;
}

int gdev_cc_initialize(volatile u8** flagOut, void* cb) {
    DBInitComm(flagOut, cb);
    CircleBufferInitialize(&gRecvCB, gRecvBuf, 0x500);
    return 0;
}

void OutputData(void* data, int length) {
    int i;
    (void)data;
    for (i = 0; i < length; i++) {
    }
}
