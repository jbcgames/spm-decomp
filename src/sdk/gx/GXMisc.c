#include <gx_internal.h>

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext *context);

extern void PPCSync(void);
extern u32 PPCMfwpar(void);
extern void PPCMtwpar(u32 val);
extern s64 OSGetTime(void);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);

static OSThreadQueue FinishQueue;
static volatile u8 DrawDone;
static GXDrawDoneCallback DrawDoneCB;
static GXDrawSyncCallback TokenCB;

void GXSetMisc(s32 token, u32 val);
void GXFlush(void);
void GXResetWriteGatherPipe(void);
void __GXAbort(void);
void GXAbortFrame(void);
void GXSetDrawSync(u16 token);
u16 GXReadDrawSync(void);
void GXDrawDone(void);
void GXPixModeSync(void);
void GXTexModeSync(void);
void GXPokeAlphaMode(s32 func, u8 threshold);
void GXPokeAlphaRead(s32 mode);
void GXPokeAlphaUpdate(u8 update_enable);
void GXPokeBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXPokeColorUpdate(u8 update_enable);
void GXPokeDstAlpha(u8 enable, u8 alpha);
void GXPokeDither(u8 dither);
void GXPokeZMode(u8 compare_enable, s32 func, u8 update_enable);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb);
void GXTokenInterruptHandler(s16 interrupt, OSContext *context);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback cb);
void GXFinishInterruptHandler(s16 interrupt, OSContext *context);
void __GXPEInit(void);

static inline void __GXAbortWait(u32 clocks) {
    s64 time0 = OSGetTime();
    s64 time1;
    do {
        time1 = OSGetTime();
    } while ((time1 - time0) <= (s64)clocks);
}

static inline u32 __GXReadMEMCounterU32(u32 regLo, u32 regHi) {
    u32 hi, hi2, lo;
    hi = __memReg[regHi];
    do {
        hi2 = hi;
        lo = __memReg[regLo];
        hi = __memReg[regHi];
    } while (hi != hi2);
    return (hi << 16) | lo;
}

static inline void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0, peCnt1;
    peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(8);
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

void GXSetMisc(s32 token, u32 val) {
    switch (token) {
        case 1:
            gx->vNum = (u16)val;
            gx->vNumNot = (u16)(gx->vNum == 0);
            gx->bpSentNot = 1;
            if (gx->vNum != 0) {
                gx->dirtyState |= 8;
            }
            break;
        case 2:
            gx->dlSaveContext = (u8)(val != 0);
            break;
        case 3:
            gx->enableAbort = (u8)(val != 0);
            break;
        case 0:
        default:
            break;
    }
}

void GXFlush(void) {
    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    PPCSync();
}

void GXResetWriteGatherPipe(void) {
    while (PPCMfwpar() & 1) {
    }
    PPCMtwpar(0x0C008000);
}

void __GXAbort(void) {
    if (gx->enableAbort && __GXIsGPFifoReady()) {
        __GXAbortWaitPECopyDone();
    }
    *(volatile u32 *)0xCC003018 = 1;
    __GXAbortWait(50);
    *(volatile u32 *)0xCC003018 = 0;
    __GXAbortWait(5);
}

void GXAbortFrame(void) {
    __GXAbort();
    if (__GXIsGPFifoReady()) {
        __GXCleanGPFifo();
        __GXInitRevisionBits();
        gx->dirtyState = 0;
        GXFlush();
    }
}

void GXSetDrawSync(u16 token) {
    s32 enabled = OSDisableInterrupts();
    u32 reg = (u32)token | 0x48000000;
    GX_WRITE_RAS_REG(reg);
    FAST_FLAG_SET(reg, token, 0, 16);
    FAST_FLAG_SET(reg, 0x47, 24, 8);
    GX_WRITE_RAS_REG(reg);
    GXFlush();
    OSRestoreInterrupts(enabled);
    gx->bpSentNot = 0;
}

u16 GXReadDrawSync(void) {
    return __peReg[7];
}

void GXDrawDone(void) {
    s32 enabled = OSDisableInterrupts();
    GX_WRITE_RAS_REG(0x45000002);
    GXFlush();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);

    {
        s32 enabled2 = OSDisableInterrupts();
        while (!DrawDone) {
            OSSleepThread(&FinishQueue);
        }
        OSRestoreInterrupts(enabled2);
    }
}

void GXPixModeSync(void) {
    GX_WRITE_RAS_REG(gx->peCtrl);
    gx->bpSentNot = 0;
}

void GXTexModeSync(void) {
    GX_WRITE_RAS_REG(0x63000000);
    gx->bpSentNot = 0;
}

void GXPokeAlphaMode(s32 func, u8 threshold) {
    __peReg[3] = (u16)((func << 8) | threshold);
}

void GXPokeAlphaRead(s32 mode) {
    u32 reg = 0;
    FAST_FLAG_SET(reg, mode, 0, 2);
    reg |= 4;
    __peReg[4] = (u16)reg;
}

void GXPokeAlphaUpdate(u8 update_enable) {
    u32 reg = __peReg[1];
    FAST_FLAG_SET(reg, update_enable, 4, 1);
    __peReg[1] = (u16)reg;
}

void GXPokeBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op) {
    u32 reg = __peReg[1];
    FAST_FLAG_SET(reg, (type == 1 || type == 3), 0, 1);
    FAST_FLAG_SET(reg, (type == 3), 11, 1);
    FAST_FLAG_SET(reg, (type == 2), 1, 1);
    FAST_FLAG_SET(reg, op, 12, 4);
    FAST_FLAG_SET(reg, src_factor, 8, 3);
    FAST_FLAG_SET(reg, dst_factor, 5, 3);
    FAST_FLAG_SET(reg, 0x41, 24, 8);
    __peReg[1] = (u16)reg;
}

void GXPokeColorUpdate(u8 update_enable) {
    u32 reg = __peReg[1];
    FAST_FLAG_SET(reg, update_enable, 3, 1);
    __peReg[1] = (u16)reg;
}

void GXPokeDstAlpha(u8 enable, u8 alpha) {
    u32 reg = 0;
    FAST_FLAG_SET(reg, alpha, 0, 8);
    FAST_FLAG_SET(reg, enable, 8, 1);
    __peReg[2] = (u16)reg;
}

void GXPokeDither(u8 dither) {
    u32 reg = __peReg[1];
    FAST_FLAG_SET(reg, dither, 2, 1);
    __peReg[1] = (u16)reg;
}

void GXPokeZMode(u8 compare_enable, s32 func, u8 update_enable) {
    u32 reg = 0;
    FAST_FLAG_SET(reg, compare_enable, 0, 1);
    FAST_FLAG_SET(reg, func, 1, 3);
    FAST_FLAG_SET(reg, update_enable, 4, 1);
    __peReg[0] = (u16)reg;
}

GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb) {
    GXDrawSyncCallback oldcb = TokenCB;
    s32 enabled = OSDisableInterrupts();
    TokenCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

void GXTokenInterruptHandler(s16 interrupt, OSContext *context) {
    u16 token;
    OSContext exceptionContext;
    (void)interrupt;

    token = __peReg[7];
    if (TokenCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        TokenCB(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    __peReg[5] |= 4;
}

GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback cb) {
    GXDrawDoneCallback oldcb = DrawDoneCB;
    s32 enabled = OSDisableInterrupts();
    DrawDoneCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

void GXFinishInterruptHandler(s16 interrupt, OSContext *context) {
    OSContext exceptionContext;
    (void)interrupt;

    __peReg[5] |= 8;
    DrawDone = 1;
    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&FinishQueue);
}

void __GXPEInit(void) {
    __OSSetInterruptHandler(18, GXTokenInterruptHandler);
    __OSSetInterruptHandler(19, GXFinishInterruptHandler);
    OSInitThreadQueue(&FinishQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    __peReg[5] |= 0xF;
}
