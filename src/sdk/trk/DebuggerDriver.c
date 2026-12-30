#include <common.h>

typedef void (*MTRCallbackType)(s32);
typedef void (*__OSInterruptHandler)(s16, void*);

extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int level);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);

extern void __DBEXIInit(void);
extern int __DBEXIReadReg(u32 cmd, void* mem, s32 size);
extern int __DBEXIWriteReg(u32 cmd, const void* mem, s32 size);
extern int __DBEXIReadRam(u32 cmd, void* mem, s32 size);
extern int __DBEXIWriteRam(u32 cmd, const void* mem, s32 size);

static MTRCallbackType pTRKCallback;
static __OSInterruptHandler pEXI2Callback;
static volatile u8 bRecvPending;
static u32 RecvDataLength;
static u32 RecvDataHeader;
static u8 SendCount = 0x80;

static void __DBMtrHandler(s16 interrupt, void* context) {
    (void)interrupt;
    (void)context;
    bRecvPending = 1;
    if (pTRKCallback != NULL) {
        pTRKCallback(0);
    }
}

static void __DBIntrHandler(s16 interrupt, void* context) {
    *(volatile u32*)0xCC003000 = 0x1000;
    if (pEXI2Callback != NULL) {
        pEXI2Callback(interrupt, context);
    }
}

void DBInitComm(volatile u8** a, MTRCallbackType b) {
    BOOL enabled = OSDisableInterrupts();
    *a = &bRecvPending;
    pTRKCallback = b;
    __DBEXIInit();
    OSRestoreInterrupts(enabled);
}

void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    pEXI2Callback = __DBMtrHandler;
    __OSSetInterruptHandler(0x19, __DBIntrHandler);
    __OSUnmaskInterrupts(0x40);
}

u32 DBQueryData(void) {
    BOOL enabled;
    u8 status;
    u32 val;

    bRecvPending = 0;
    if (RecvDataLength == 0) {
        enabled = OSDisableInterrupts();
        __DBEXIReadReg(0x34000000, &status, 1);
        if (!(status & 8)) {
            __DBEXIReadReg(0x34000200, &val, 4);
            if ((val & 0x1F000000) == 0x1F000000) {
                RecvDataHeader = val;
                RecvDataLength = val & 0x1FFF;
                bRecvPending = 1;
            }
        }
        OSRestoreInterrupts(enabled);
    }
    return RecvDataLength;
}

BOOL DBRead(void* data, s32 size) {
    BOOL enabled;
    u32 addr;

    enabled = OSDisableInterrupts();
    addr = ((RecvDataHeader & 0x10000) ? 0x00D10800 : 0x00D10000) + 0x1000;
    __DBEXIReadRam((addr << 6) & 0x3FFFFFC0, data, (size + 3) & ~3);
    RecvDataLength = 0;
    bRecvPending = 0;
    OSRestoreInterrupts(enabled);
    return 0;
}

BOOL DBWrite(const void* data, s32 size) {
    BOOL enabled;
    u32 cmd;
    u32 alignedSize;
    u8 status;

    enabled = OSDisableInterrupts();
    do {
        __DBEXIReadReg(0x34000000, &status, 1);
    } while (status & 4);

    SendCount++;
    alignedSize = (size + 3) & ~3;
    cmd = (((SendCount & 1) ? 0xD10800 : 0xD10000) << 6) & 0x3FFFFFC0;
    cmd |= 0x80000000;
    while (!__DBEXIWriteRam(cmd, data, alignedSize)) {
    }

    do {
        __DBEXIReadReg(0x34000000, &status, 1);
    } while (status & 4);

    cmd = 0x1F000000 | ((u32)SendCount << 16) | (size & 0x1FFF);
    while (!__DBEXIWriteReg(0xB4000100, &cmd, 4)) {
    }

    do {
        __DBEXIReadReg(0x34000000, &status, 1);
    } while (status & 4);

    OSRestoreInterrupts(enabled);
    return 0;
}

void DBOpen(void) {}
void DBClose(void) {}
