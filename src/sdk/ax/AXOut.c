#include <common.h>

typedef void (*AXOutCallback)(void);
typedef void (*AXExceedCallback)(u32 cycles);
typedef void (*DSPCallback)(void *task);

typedef struct AXPROFILE {
    s64 axFrameStart;
    s64 auxProcessingStart;
    s64 auxProcessingEnd;
    s64 userCallbackStart;
    s64 userCallbackEnd;
    s64 axFrameEnd;
    u32 axNumVoices;
    u32 pad;
} AXPROFILE;

typedef struct DSPTaskInfo {
    volatile u32 state;
    u32 priority;
    u32 flags;
    u16 *iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16 *dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct DSPTaskInfo *next;
    struct DSPTaskInfo *prev;
    s64 t_context;
    s64 t_task;
} DSPTaskInfo;

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

extern s64 OSGetTime(void);
extern u32 AIGetDMABytesLeft(void);
extern void AIInitDMA(u32 addr, u32 length);
extern void AIStartDMA(void);
extern void AIStopDMA(void);
extern void AIRegisterDMACallback(void (*cb)(void));
extern void __AXSyncPBs(u32 cycles);
extern void __AXPrintStudio(void);
extern void *__AXGetCommandListAddress(void);
extern void DSPSendMailToDSP(u32 mail);
extern u32 DSPCheckMailToDSP(void);
extern void __AXServiceCallbackStack(void);
extern void __AXProcessAux(void);
extern void __AXNextFrame(void *surround, void *lr, void **rmt);
extern u32 __AXGetNumVoices(void);
extern AXPROFILE *__AXGetCurrentProfile(void);
extern void DSPAssertTask(DSPTaskInfo *task);
extern void OSWakeupThread(OSThreadQueue *queue);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSInitThreadQueue(OSThreadQueue *queue);
extern s32 DSPCheckInit(void);
extern void DSPInit(void);
extern DSPTaskInfo *DSPAddTask(DSPTaskInfo *task);
extern void DSPCancelTask(DSPTaskInfo *task);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);

extern u16 axDspSlave[];
extern u16 axDspSlaveLength;
extern u16 axDspInitVector;
extern u16 axDspResumeVector;

static AXPROFILE __AXLocalProfile __attribute__((aligned(32)));
static s16 __AXRmtOutBuffer[4][180] __attribute__((aligned(32)));
static s32 __AXOutSBuffer[192] __attribute__((aligned(32)));
static s16 __AXOutBuffer[3][192] __attribute__((aligned(32)));
static DSPTaskInfo task __attribute__((aligned(32)));
static u16 dram_image[32] __attribute__((aligned(32)));

static u32 __AXOutFrame;
static u32 __AXAiDmaFrame;
static u32 __AXOutDspReady;
static AXOutCallback __AXUserCallback;
static volatile u32 __AXOutDspInit;
static u32 __AXOutDspDone;
static u32 __AXOutDspDone2;
static OSThreadQueue __AXOutThreadQueue;
static u32 __AXOutputBufferMode;
static s32 __AXRmtBuffLen;
static s32 __AXRmtDspPtr;
static s32 __AXRmtCpuPtr;
static AXExceedCallback __AXExceedCallback;

u32 __AXOutNewFrame(void);
void __AXOutAiCallback(void);
void __AXDSPInitCallback(void *task);
void __AXDSPResumeCallback(void *task);
void __AXDSPDoneCallback(void *task);
void __AXDSPRequestCallback(void *task);
void __AXOutInitDSP(void);
void __AXOutInit(u32 outputBufferMode);
void __AXOutQuit(void);
AXOutCallback AXRegisterCallback(AXOutCallback callback);
s32 AXRmtGetSamplesLeft(void);
s32 AXRmtGetSamples(s32 chan, s16 *out, s32 num);
s32 AXRmtAdvancePtr(s32 num);

u32 __AXOutNewFrame(void) {
    u32 cycles;
    void *cl;
    void *rmt[4];
    s32 ptr;
    AXPROFILE *profile;

    __AXLocalProfile.axFrameStart = OSGetTime();
    cycles = (96 - (AIGetDMABytesLeft() >> 2)) * 3797;

    if (__AXOutputBufferMode == 1) {
        __AXSyncPBs(0);
    } else {
        __AXSyncPBs(24400);
    }

    __AXPrintStudio();
    cl = __AXGetCommandListAddress();
    DSPSendMailToDSP(0xBABE0080);
    while (DSPCheckMailToDSP() != 0) {}
    DSPSendMailToDSP((u32)cl);
    while (DSPCheckMailToDSP() != 0) {}

    __AXServiceCallbackStack();

    __AXLocalProfile.auxProcessingStart = OSGetTime();
    __AXProcessAux();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();

    __AXLocalProfile.userCallbackStart = OSGetTime();
    if (__AXUserCallback != NULL) {
        __AXUserCallback();
    }
    __AXLocalProfile.userCallbackEnd = OSGetTime();

    rmt[0] = &__AXRmtOutBuffer[0][__AXRmtDspPtr];
    rmt[1] = &__AXRmtOutBuffer[1][__AXRmtDspPtr];
    rmt[2] = &__AXRmtOutBuffer[2][__AXRmtDspPtr];
    rmt[3] = &__AXRmtOutBuffer[3][__AXRmtDspPtr];

    ptr = __AXRmtDspPtr + 18;
    if (ptr >= __AXRmtBuffLen) {
        ptr = 0;
    }
    if (__AXRmtCpuPtr >= __AXRmtDspPtr && __AXRmtCpuPtr < __AXRmtDspPtr + 18) {
        __AXRmtCpuPtr = ptr;
    }
    __AXRmtDspPtr = ptr;

    __AXNextFrame(__AXOutSBuffer, __AXOutBuffer[__AXOutFrame], rmt);
    __AXOutFrame++;

    if (__AXOutputBufferMode == 1) {
        __AXOutFrame %= 3;
    } else {
        __AXOutFrame &= 1;
        AIInitDMA((u32)__AXOutBuffer[__AXOutFrame], 0x180);
    }

    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = __AXGetNumVoices();

    profile = __AXGetCurrentProfile();
    if (profile != NULL) {
        *profile = __AXLocalProfile;
    }

    return cycles;
}

void __AXOutAiCallback(void) {
    if (__AXOutDspReady == 1) {
        __AXOutDspReady = 0;
        __AXOutNewFrame();
    } else {
        __AXOutDspReady = 2;
        DSPAssertTask(&task);
    }

    if (__AXOutputBufferMode == 1) {
        u32 next;
        AIInitDMA((u32)__AXOutBuffer[__AXAiDmaFrame], 0x180);
        next = __AXAiDmaFrame;
        next = (next + 1) % 3;
        if (next != __AXOutFrame) {
            __AXAiDmaFrame = next;
        }
    }
}

void __AXDSPInitCallback(void *task) {
    (void)task;
    __AXOutDspInit = 1;
}

void __AXDSPResumeCallback(void *task) {
    u32 cycles;
    (void)task;
    if (__AXOutDspReady == 2) {
        __AXOutDspReady = 0;
        cycles = __AXOutNewFrame();
        if (__AXExceedCallback != NULL) {
            __AXExceedCallback(cycles);
        }
    } else {
        __AXOutDspReady = 1;
    }
}

void __AXDSPDoneCallback(void *task) {
    (void)task;
    __AXOutDspDone = 1;
    OSWakeupThread(&__AXOutThreadQueue);
}

void __AXDSPRequestCallback(void *task) {
    (void)task;
}

void __AXOutInitDSP(void) {
    task.priority = 0;
    task.iram_mmem_addr = axDspSlave;
    task.iram_length = axDspSlaveLength;
    task.iram_addr = 0;
    task.dram_mmem_addr = dram_image;
    task.dram_length = 0x40;
    task.dram_addr = 0xCD2;
    task.dsp_init_vector = axDspInitVector;
    task.dsp_resume_vector = axDspResumeVector;
    task.init_cb = __AXDSPInitCallback;
    task.res_cb = __AXDSPResumeCallback;
    task.done_cb = __AXDSPDoneCallback;
    task.req_cb = __AXDSPRequestCallback;

    __AXOutDspInit = 0;
    __AXOutDspDone = 0;

    OSInitThreadQueue(&__AXOutThreadQueue);
    if (!DSPCheckInit()) {
        DSPInit();
    }
    DSPAddTask(&task);
    while (__AXOutDspInit == 0) {}
}

void __AXOutInit(u32 outputBufferMode) {
    u32 i;
    u32 *p;
    void *rmt[4];

    __AXOutFrame = 0;
    __AXAiDmaFrame = 0;
    __AXOutputBufferMode = outputBufferMode;
    __AXOutDspDone2 = 0;

    p = (u32 *)__AXOutBuffer;
    for (i = 0; i < 0x120; i++) {
        *p++ = 0;
    }
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));

    p = (u32 *)__AXOutSBuffer;
    for (i = 0; i < 0xC0; i++) {
        *p++ = 0;
    }
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));

    p = (u32 *)__AXRmtOutBuffer;
    for (i = 0; i < 0x168; i++) {
        *p++ = 0;
    }
    DCFlushRange(__AXRmtOutBuffer, sizeof(__AXRmtOutBuffer));

    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);

    rmt[0] = &__AXRmtOutBuffer[0][0];
    rmt[1] = &__AXRmtOutBuffer[1][0];
    rmt[2] = &__AXRmtOutBuffer[2][0];
    rmt[3] = &__AXRmtOutBuffer[3][0];

    __AXRmtCpuPtr = 18;
    __AXRmtDspPtr = 18;
    __AXRmtBuffLen = 180;

    if (__AXOutputBufferMode == 1) {
        __AXNextFrame(__AXOutSBuffer, __AXOutBuffer[2], rmt);
    } else {
        __AXNextFrame(__AXOutSBuffer, __AXOutBuffer[1], rmt);
    }

    __AXOutDspReady = 1;
    __AXUserCallback = NULL;

    if (__AXOutputBufferMode == 1) {
        AIInitDMA((u32)__AXOutBuffer[__AXAiDmaFrame], 0x180);
        __AXAiDmaFrame++;
    } else {
        AIInitDMA((u32)__AXOutBuffer[__AXOutFrame], 0x180);
    }

    AIStartDMA();
    __AXExceedCallback = NULL;
}

void __AXOutQuit(void) {
    s32 old = OSDisableInterrupts();
    __AXUserCallback = NULL;
    DSPCancelTask(&task);
    OSSleepThread(&__AXOutThreadQueue);
    AIStopDMA();
    __AXExceedCallback = NULL;
    OSRestoreInterrupts(old);
}

AXOutCallback AXRegisterCallback(AXOutCallback callback) {
    AXOutCallback oldCb = __AXUserCallback;
    s32 old = OSDisableInterrupts();
    __AXUserCallback = callback;
    OSRestoreInterrupts(old);
    return oldCb;
}

s32 AXRmtGetSamplesLeft(void) {
    s32 samples = __AXRmtDspPtr - 36;
    if (samples < 0) {
        samples += __AXRmtBuffLen;
    }
    samples -= __AXRmtCpuPtr;
    if (samples < 0) {
        samples += __AXRmtBuffLen;
    }
    return samples;
}

s32 AXRmtGetSamples(s32 chan, s16 *out, s32 num) {
    s32 avail;
    s32 actual;
    s32 i;
    s32 ptr;

    avail = __AXRmtDspPtr - 36;
    if (avail < 0) {
        avail += __AXRmtBuffLen;
    }
    avail -= __AXRmtCpuPtr;
    if (avail < 0) {
        avail += __AXRmtBuffLen;
    }

    actual = (num > avail) ? avail : num;
    ptr = __AXRmtCpuPtr;
    for (i = 0; i < actual; i++) {
        *out++ = __AXRmtOutBuffer[chan][ptr];
        ptr++;
        if (ptr >= __AXRmtBuffLen) {
            ptr = 0;
        }
    }

    DCInvalidateRange(__AXRmtOutBuffer[chan], (u32)(__AXRmtBuffLen * 2));
    return actual;
}

s32 AXRmtAdvancePtr(s32 num) {
    s32 avail;
    s32 actual;

    avail = __AXRmtDspPtr - 36;
    if (avail < 0) {
        avail += __AXRmtBuffLen;
    }
    avail -= __AXRmtCpuPtr;
    if (avail < 0) {
        avail += __AXRmtBuffLen;
    }

    actual = (num > avail) ? avail : num;
    __AXRmtCpuPtr += actual;
    if (__AXRmtCpuPtr >= __AXRmtBuffLen) {
        __AXRmtCpuPtr -= __AXRmtBuffLen;
    }
    return actual;
}
