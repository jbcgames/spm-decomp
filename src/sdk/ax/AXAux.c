#include <common.h>

typedef void (*AXAuxCallback)(void *data, void *context);

extern void *memset(void *dst, s32 val, u32 n);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern u32 __AXClMode;

static s32 __AXBufferAuxA[3][384] __attribute__((aligned(32)));
static s32 __AXBufferAuxB[3][384] __attribute__((aligned(32)));
static s32 __AXBufferAuxC[3][288] __attribute__((aligned(32)));

static AXAuxCallback __AXCallbackAuxA;
static AXAuxCallback __AXCallbackAuxB;
static AXAuxCallback __AXCallbackAuxC;

static void *__AXContextAuxA;
static void *__AXContextAuxB;
static void *__AXContextAuxC;

static u32 __AXAuxADspWritePosition;
static u32 __AXAuxADspReadPosition;
static u32 __AXAuxCpuReadWritePosition;

static u8 __AXAuxAUserFlag[3];
static u8 __AXAuxBUserFlag[3];
static u8 __AXAuxCUserFlag[3];

void __AXAuxInit(void);
void __AXAuxQuit(void);
void __AXGetAuxAInput(void **p);
void __AXGetAuxAOutput(void **p);
void __AXGetAuxAInputDpl2(void **p);
void __AXGetAuxAOutputDpl2R(void **p);
void __AXGetAuxAOutputDpl2Ls(void **p);
void __AXGetAuxAOutputDpl2Rs(void **p);
void __AXGetAuxBInput(void **p);
void __AXGetAuxBOutput(void **p);
void __AXGetAuxBInputDpl2(void **p);
void __AXGetAuxBOutputDpl2R(void **p);
void __AXGetAuxBOutputDpl2Ls(void **p);
void __AXGetAuxBOutputDpl2Rs(void **p);
void __AXGetAuxCInput(void **p);
void __AXGetAuxCOutput(void **p);
void __AXProcessAux(void);
void AXRegisterAuxACallback(AXAuxCallback callback, void *context);
void AXRegisterAuxBCallback(AXAuxCallback callback, void *context);
void AXRegisterAuxCCallback(AXAuxCallback callback, void *context);
void AXGetAuxACallback(AXAuxCallback *callback, void **context);
void AXGetAuxBCallback(AXAuxCallback *callback, void **context);
void AXGetAuxCCallback(AXAuxCallback *callback, void **context);

void __AXAuxInit(void) {
    u32 i;
    __AXCallbackAuxA = NULL;
    __AXCallbackAuxB = NULL;
    __AXCallbackAuxC = NULL;
    __AXContextAuxA = NULL;
    __AXContextAuxB = NULL;
    __AXContextAuxC = NULL;

    __AXAuxADspWritePosition = 0;
    __AXAuxADspReadPosition = 1;
    __AXAuxCpuReadWritePosition = 2;

    for (i = 0; i < 288; i++) {
        __AXBufferAuxA[0][i] = 0;
        __AXBufferAuxB[0][i] = 0;
        __AXBufferAuxC[0][i] = 0;
    }

    memset(__AXAuxAUserFlag, 0, sizeof(__AXAuxAUserFlag));
    memset(__AXAuxBUserFlag, 0, sizeof(__AXAuxBUserFlag));
    memset(__AXAuxCUserFlag, 0, sizeof(__AXAuxCUserFlag));
}

void __AXAuxQuit(void) {
    __AXCallbackAuxA = NULL;
    __AXCallbackAuxB = NULL;
    __AXCallbackAuxC = NULL;
}

void __AXGetAuxAInput(void **p) {
    if (__AXCallbackAuxA != NULL) {
        *p = &__AXBufferAuxA[__AXAuxADspWritePosition][0];
    } else {
        *p = NULL;
    }
}

void __AXGetAuxAOutput(void **p) {
    *p = &__AXBufferAuxA[__AXAuxADspReadPosition][0];
}

void __AXGetAuxAInputDpl2(void **p) {
    *p = &__AXBufferAuxA[__AXAuxADspWritePosition][288];
}

void __AXGetAuxAOutputDpl2R(void **p) {
    *p = &__AXBufferAuxA[__AXAuxADspReadPosition][96];
}

void __AXGetAuxAOutputDpl2Ls(void **p) {
    *p = &__AXBufferAuxA[__AXAuxADspReadPosition][192];
}

void __AXGetAuxAOutputDpl2Rs(void **p) {
    *p = &__AXBufferAuxA[__AXAuxADspReadPosition][288];
}

void __AXGetAuxBInput(void **p) {
    if (__AXCallbackAuxB != NULL) {
        *p = &__AXBufferAuxB[__AXAuxADspWritePosition][0];
    } else {
        *p = NULL;
    }
}

void __AXGetAuxBOutput(void **p) {
    *p = &__AXBufferAuxB[__AXAuxADspReadPosition][0];
}

void __AXGetAuxBInputDpl2(void **p) {
    *p = &__AXBufferAuxB[__AXAuxADspWritePosition][288];
}

void __AXGetAuxBOutputDpl2R(void **p) {
    *p = &__AXBufferAuxB[__AXAuxADspReadPosition][96];
}

void __AXGetAuxBOutputDpl2Ls(void **p) {
    *p = &__AXBufferAuxB[__AXAuxADspReadPosition][192];
}

void __AXGetAuxBOutputDpl2Rs(void **p) {
    *p = &__AXBufferAuxB[__AXAuxADspReadPosition][288];
}

void __AXGetAuxCInput(void **p) {
    if (__AXCallbackAuxC != NULL) {
        *p = &__AXBufferAuxC[__AXAuxADspWritePosition][0];
    } else {
        *p = NULL;
    }
}

void __AXGetAuxCOutput(void **p) {
    *p = &__AXBufferAuxC[__AXAuxADspReadPosition][0];
}

void __AXProcessAux(void) {
    u32 *data[4];

    if (__AXCallbackAuxA != NULL && __AXAuxAUserFlag[__AXAuxCpuReadWritePosition] == 0) {
        if (__AXClMode == 2) {
            data[0] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][0];
            data[1] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][96];
            data[2] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][192];
            data[3] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][288];
            DCInvalidateRange(data[0], 0x600);
            __AXCallbackAuxA(data, __AXContextAuxA);
            DCFlushRange(data[0], 0x600);
        } else {
            data[0] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][0];
            data[1] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][96];
            data[2] = (u32 *)&__AXBufferAuxA[__AXAuxCpuReadWritePosition][192];
            DCInvalidateRange(data[0], 0x480);
            __AXCallbackAuxA(data, __AXContextAuxA);
            DCFlushRange(data[0], 0x480);
        }
    }

    if (__AXCallbackAuxB != NULL && __AXAuxBUserFlag[__AXAuxCpuReadWritePosition] == 0) {
        if (__AXClMode == 2) {
            data[0] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][0];
            data[1] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][96];
            data[2] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][192];
            data[3] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][288];
            DCInvalidateRange(data[0], 0x600);
            __AXCallbackAuxB(data, __AXContextAuxB);
            DCFlushRange(data[0], 0x600);
        } else {
            data[0] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][0];
            data[1] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][96];
            data[2] = (u32 *)&__AXBufferAuxB[__AXAuxCpuReadWritePosition][192];
            DCInvalidateRange(data[0], 0x480);
            __AXCallbackAuxB(data, __AXContextAuxB);
            DCFlushRange(data[0], 0x480);
        }
    }

    if (__AXCallbackAuxC != NULL && __AXAuxCUserFlag[__AXAuxCpuReadWritePosition] == 0) {
        data[0] = (u32 *)&__AXBufferAuxC[__AXAuxCpuReadWritePosition][0];
        data[1] = (u32 *)&__AXBufferAuxC[__AXAuxCpuReadWritePosition][96];
        data[2] = (u32 *)&__AXBufferAuxC[__AXAuxCpuReadWritePosition][192];
        DCInvalidateRange(data[0], 0x480);
        __AXCallbackAuxC(data, __AXContextAuxC);
        DCFlushRange(data[0], 0x480);
    }

    __AXAuxADspWritePosition++;
    __AXAuxADspWritePosition %= 3;
    __AXAuxADspReadPosition++;
    __AXAuxADspReadPosition %= 3;
    __AXAuxCpuReadWritePosition++;
    __AXAuxCpuReadWritePosition %= 3;
}

void AXRegisterAuxACallback(AXAuxCallback callback, void *context) {
    s32 old = OSDisableInterrupts();
    __AXCallbackAuxA = callback;
    __AXContextAuxA = context;
    if (callback == NULL) {
        memset(__AXAuxAUserFlag, 1, sizeof(__AXAuxAUserFlag));
    }
    OSRestoreInterrupts(old);
}

void AXRegisterAuxBCallback(AXAuxCallback callback, void *context) {
    s32 old = OSDisableInterrupts();
    __AXCallbackAuxB = callback;
    __AXContextAuxB = context;
    if (callback == NULL) {
        memset(__AXAuxBUserFlag, 1, sizeof(__AXAuxBUserFlag));
    }
    OSRestoreInterrupts(old);
}

void AXRegisterAuxCCallback(AXAuxCallback callback, void *context) {
    s32 old = OSDisableInterrupts();
    __AXCallbackAuxC = callback;
    __AXContextAuxC = context;
    if (callback == NULL) {
        memset(__AXAuxCUserFlag, 1, sizeof(__AXAuxCUserFlag));
    }
    OSRestoreInterrupts(old);
}

void AXGetAuxACallback(AXAuxCallback *callback, void **context) {
    *callback = __AXCallbackAuxA;
    *context = __AXContextAuxA;
}

void AXGetAuxBCallback(AXAuxCallback *callback, void **context) {
    *callback = __AXCallbackAuxB;
    *context = __AXContextAuxB;
}

void AXGetAuxCCallback(AXAuxCallback *callback, void **context) {
    *callback = __AXCallbackAuxC;
    *context = __AXContextAuxC;
}
