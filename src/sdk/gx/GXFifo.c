#include <common.h>
#include <gx_internal.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef struct OSThread OSThread;
typedef void (*GXBreakPtCallback)(void);
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext *context);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern s32 OSResumeThread(OSThread *thread);
extern s32 OSSuspendThread(OSThread *thread);
extern OSThread *OSGetCurrentThread(void);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void OSReport(const char *msg, ...);
extern void PPCSync(void);
extern void GXFlush(void);
extern void *memset(void *dst, int val, u32 n);

static u8 CPUFifoReady;
static u8 GPFifoReady;
static u32 __GXOverflowCount;
static u32 __GXCurrentBP;
static GXBreakPtCallback BreakPointCB;
static BOOL __GXOverflowed;
static OSThread *__GXCurrentThread;
static u8 CPGPLinked;
static __GXFifoObj GPFifo;
static __GXFifoObj CPUFifo;

void GXCPInterruptHandler(s16 interrupt, OSContext *context);
void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);
u8 CPGPLinkCheck(void);
void GXSetCPUFifo(GXFifoObj *fifo);
void GXSetGPFifo(GXFifoObj *fifo);
void __GXSaveFifo(void);
u8 __GXIsGPFifoReady(void);
u8 GXGetCPUFifo(GXFifoObj *fifo);
u32 GXGetFifoCount(GXFifoObj *fifo);
u8 GXGetFifoWrap(GXFifoObj *fifo);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback cb);
void __GXFifoInit(void);
void __GXCleanGPFifo(void);
u32 GXResetOverflowCount(void);

#define __GXFifoReadEnable()          \
    do {                              \
        SET_REG_FIELD(gx->cpEnable, 1, 0, 1); \
        __cpReg[1] = (u16)gx->cpEnable; \
    } while (0)

#define __GXFifoReadDisable()         \
    do {                              \
        SET_REG_FIELD(gx->cpEnable, 1, 0, 0); \
        __cpReg[1] = (u16)gx->cpEnable; \
    } while (0)

#define __GXFifoLink(en)              \
    do {                              \
        SET_REG_FIELD(gx->cpEnable, 1, 4, (en) ? 1 : 0); \
        __cpReg[1] = (u16)gx->cpEnable; \
    } while (0)

#define __GXWriteFifoIntEnable(hi, lo) \
    do {                               \
        SET_REG_FIELD(gx->cpEnable, 1, 2, (hi)); \
        SET_REG_FIELD(gx->cpEnable, 1, 3, (lo)); \
        __cpReg[1] = (u16)gx->cpEnable; \
    } while (0)

#define __GXWriteFifoIntReset(hi, lo)  \
    do {                               \
        SET_REG_FIELD(gx->cpClr, 1, 0, (hi)); \
        SET_REG_FIELD(gx->cpClr, 1, 1, (lo)); \
        __cpReg[2] = (u16)gx->cpClr;   \
    } while (0)

static void __GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    realFifo->rdPtr = readPtr;
    realFifo->wrPtr = writePtr;
    realFifo->count = (u8 *)writePtr - (u8 *)readPtr;
    if (realFifo->count < 0) {
        realFifo->count += realFifo->size;
    }
    OSRestoreInterrupts(enabled);
}

static void __GXInitFifoLimits(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    realFifo->hiWatermark = hiWatermark;
    realFifo->loWatermark = loWatermark;
}

static void GXOverflowHandler(s16 interrupt, OSContext *context) {
    (void)interrupt;
    (void)context;
    __GXOverflowCount++;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    __GXOverflowed = TRUE;
    OSSuspendThread(__GXCurrentThread);
}

static void GXUnderflowHandler(s16 interrupt, OSContext *context) {
    (void)interrupt;
    (void)context;
    OSResumeThread(__GXCurrentThread);
    __GXOverflowed = FALSE;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

static void GXBreakPointHandler(s16 interrupt, OSContext *context) {
    OSContext exceptionContext;

    (void)interrupt;
    SET_REG_FIELD(gx->cpEnable, 1, 5, 0);
    __cpReg[1] = (u16)gx->cpEnable;
    if (BreakPointCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        BreakPointCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void GXCPInterruptHandler(s16 interrupt, OSContext *context) {
    gx->cpStatus = __cpReg[0];
    if (((gx->cpEnable >> 3) & 1) && ((gx->cpStatus >> 1) & 1)) {
        GXUnderflowHandler(interrupt, context);
    }
    if (((gx->cpEnable >> 2) & 1) && ((gx->cpStatus >> 0) & 1)) {
        GXOverflowHandler(interrupt, context);
    }
    if (((gx->cpEnable >> 5) & 1) && ((gx->cpStatus >> 4) & 1)) {
        GXBreakPointHandler(interrupt, context);
    }
}

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;

    realFifo->base = (u8 *)base;
    realFifo->top = (u8 *)base + size - 4;
    realFifo->size = size;
    realFifo->count = 0;
    __GXInitFifoLimits(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    __GXInitFifoPtrs(fifo, base, base);
}

u8 CPGPLinkCheck(void) {
    u32 check = 0;
    s32 check2;
    s32 check3;

    if (!CPUFifoReady || !GPFifoReady) {
        return 0;
    }

    if (CPUFifo.base == GPFifo.base) {
        check = 1;
    }
    if (CPUFifo.top == GPFifo.top) {
        check++;
    }
    if (check == 2) {
        return 1;
    }

    check2 = (s32)(CPUFifo.top - GPFifo.base);
    check3 = (s32)(GPFifo.top - CPUFifo.base);
    if ((check2 > 0 && check3 > 0) || (check2 < 0 && check3 < 0)) {
        OSReport("CPUFifo: %08X - %08X\n", CPUFifo.base, CPUFifo.top);
        OSReport("GP Fifo: %08X - %08X\n", GPFifo.base, GPFifo.top);
    }
    return 0;
}

void GXSetCPUFifo(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    BOOL enabled = OSDisableInterrupts();

    if (fifo == NULL) {
        CPUFifoReady = 0;
        CPGPLinked = 0;
        CPUFifo.bind_gp = 0;
        CPUFifo.bind_cpu = 0;
        OSRestoreInterrupts(enabled);
        return;
    }

    CPUFifo = *realFifo;
    CPUFifoReady = 1;
    CPUFifo.bind_cpu = 1;

    if (CPGPLinkCheck()) {
        CPGPLinked = 1;
        CPUFifo.bind_gp = 1;
        __piReg[3] = (u32)CPUFifo.base & 0x3FFFFFFF;
        __piReg[4] = (u32)CPUFifo.top & 0x3FFFFFFF;
        {
            u32 reg = 0;
            SET_REG_FIELD(reg, 24, 5, (u32)CPUFifo.wrPtr >> 5);
            __piReg[5] = reg;
        }
        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        CPUFifo.bind_gp = 0;
        if (CPGPLinked) {
            __GXFifoLink(0);
            CPGPLinked = 0;
        }
        __GXWriteFifoIntEnable(0, 0);
        __piReg[3] = (u32)CPUFifo.base & 0x3FFFFFFF;
        __piReg[4] = (u32)CPUFifo.top & 0x3FFFFFFF;
        {
            u32 reg = 0;
            SET_REG_FIELD(reg, 24, 5, (u32)CPUFifo.wrPtr >> 5);
            __piReg[5] = reg;
        }
    }

    PPCSync();
    OSRestoreInterrupts(enabled);
}

void GXSetGPFifo(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    BOOL enabled = OSDisableInterrupts();

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);

    if (fifo == NULL) {
        GPFifoReady = 0;
        CPGPLinked = 0;
        __GXFifoLink(0);
        GPFifo.bind_cpu = 0;
        GPFifo.bind_gp = 0;
        OSRestoreInterrupts(enabled);
        return;
    }

    GPFifo = *realFifo;
    GPFifoReady = 1;
    GPFifo.bind_gp = 1;

    __cpReg[16] = (u16)((u32)GPFifo.base & 0xFFFF);
    __cpReg[18] = (u16)((u32)GPFifo.top & 0xFFFF);
    __cpReg[24] = (u16)(GPFifo.count & 0xFFFF);
    __cpReg[26] = (u16)((u32)GPFifo.wrPtr & 0xFFFF);
    __cpReg[28] = (u16)((u32)GPFifo.rdPtr & 0xFFFF);
    __cpReg[20] = (u16)(GPFifo.hiWatermark & 0xFFFF);
    __cpReg[22] = (u16)(GPFifo.loWatermark & 0xFFFF);

    __cpReg[17] = (u16)(((u32)GPFifo.base >> 16) & 0x3FFF);
    __cpReg[19] = (u16)(((u32)GPFifo.top >> 16) & 0x3FFF);
    __cpReg[25] = (u16)(GPFifo.count >> 16);
    __cpReg[27] = (u16)(((u32)GPFifo.wrPtr >> 16) & 0x3FFF);
    __cpReg[29] = (u16)(((u32)GPFifo.rdPtr >> 16) & 0x3FFF);
    __cpReg[21] = (u16)(GPFifo.hiWatermark >> 16);
    __cpReg[23] = (u16)(GPFifo.loWatermark >> 16);

    PPCSync();

    if (CPGPLinkCheck()) {
        CPGPLinked = 1;
        GPFifo.bind_cpu = 1;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        CPGPLinked = 0;
        GPFifo.bind_cpu = 0;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }

    {
        u32 reg = gx->cpEnable;
        SET_REG_FIELD(reg, 1, 1, 0);
        SET_REG_FIELD(reg, 1, 5, 0);
        __cpReg[1] = (u16)reg;
        __cpReg[1] = (u16)gx->cpEnable;
    }

    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

void __GXSaveFifo(void) {
    BOOL enabled = OSDisableInterrupts();

    if (CPUFifoReady) {
        u32 reg = __piReg[5];
        CPUFifo.wrPtr = (void *)((reg & 0x1FFFFFE0) + 0x80000000);
        CPUFifo.wrap = (u8)((reg >> 29) & 1);
    }

    if (GPFifoReady) {
        GPFifo.rdPtr = (void *)((((u32)__cpReg[29] << 16) | (u32)__cpReg[28]) + 0x80000000);
        GPFifo.count = (s32)(((u32)__cpReg[25] << 16) | (u32)__cpReg[24]);
    }

    if (CPGPLinked) {
        CPUFifo.rdPtr = GPFifo.rdPtr;
        CPUFifo.count = GPFifo.count;
        GPFifo.wrPtr = CPUFifo.wrPtr;
        GPFifo.wrap = CPUFifo.wrap;
    } else if (CPUFifoReady) {
        CPUFifo.count = (u8 *)CPUFifo.wrPtr - (u8 *)CPUFifo.rdPtr;
        if (CPUFifo.count < 0) {
            CPUFifo.count += CPUFifo.size;
        }
    }

    OSRestoreInterrupts(enabled);
}

u8 __GXIsGPFifoReady(void) {
    return GPFifoReady;
}

u8 GXGetCPUFifo(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    if (!CPUFifoReady) {
        return 0;
    }
    GXFlush();
    __GXSaveFifo();
    *realFifo = CPUFifo;
    return 1;
}

u32 GXGetFifoCount(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    return (u32)realFifo->count;
}

u8 GXGetFifoWrap(GXFifoObj *fifo) {
    __GXFifoObj *realFifo = (__GXFifoObj *)fifo;
    return realFifo->wrap;
}

GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback cb) {
    GXBreakPtCallback oldcb = BreakPointCB;
    BOOL enabled = OSDisableInterrupts();
    BreakPointCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(17, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    __GXOverflowed = FALSE;
    memset(&CPUFifo, 0, sizeof(__GXFifoObj));
    memset(&GPFifo, 0, sizeof(__GXFifoObj));
    CPUFifoReady = 0;
    GPFifoReady = 0;
}

void __GXCleanGPFifo(void) {
    BOOL enabled;

    if (!GPFifoReady) {
        return;
    }

    enabled = OSDisableInterrupts();
    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);

    GPFifo.rdPtr = GPFifo.wrPtr;
    GPFifo.count = 0;

    __cpReg[24] = (u16)(GPFifo.count & 0xFFFF);
    __cpReg[26] = (u16)((u32)GPFifo.wrPtr & 0xFFFF);
    __cpReg[28] = (u16)((u32)GPFifo.rdPtr & 0xFFFF);

    __cpReg[25] = (u16)(GPFifo.count >> 16);
    __cpReg[27] = (u16)(((u32)GPFifo.wrPtr >> 16) & 0x3FFF);
    __cpReg[29] = (u16)(((u32)GPFifo.rdPtr >> 16) & 0x3FFF);

    PPCSync();

    if (CPGPLinked) {
        u32 reg = 0;
        CPUFifo.rdPtr = GPFifo.rdPtr;
        CPUFifo.wrPtr = GPFifo.wrPtr;
        CPUFifo.count = GPFifo.count;
        SET_REG_FIELD(reg, 24, 5, (u32)GPFifo.wrPtr >> 5);
        __piReg[5] = reg;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    }

    SET_REG_FIELD(gx->cpEnable, 1, 1, 0);
    SET_REG_FIELD(gx->cpEnable, 1, 5, 0);
    __cpReg[1] = (u16)gx->cpEnable;
    __GXCurrentBP = 0;
    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

u32 GXResetOverflowCount(void) {
    u32 old = __GXOverflowCount;
    __GXOverflowCount = 0;
    return old;
}
