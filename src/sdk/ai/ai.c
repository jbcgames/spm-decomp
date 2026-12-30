#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef void (*AIDCallback)(void);
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext *context);

extern void OSRegisterVersion(const char *id);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern s64 OSGetTime(void);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);

static const char *__AIVersion = "<< RVL_SDK - AI \trelease build: Dec 11 2006 15:52:16 (0x4199_60831) >>";

static AIDCallback __AID_Callback;
static u8 *__CallbackStack;
static u8 *__OldStack;
static s64 bound_32KHz;
static s64 bound_48KHz;
static s64 min_wait;
static s64 max_wait;
static s64 buffer;
static BOOL __AID_Active;
static BOOL __AI_init_flag;

#define AI_REG ((volatile u32 *)0xCD006C00)
#define DSP_REG ((volatile u16 *)0xCC005000)

AIDCallback AIRegisterDMACallback(AIDCallback callback);
void AIInitDMA(u32 start_addr, u32 length);
void AIStartDMA(void);
void AIStopDMA(void);
u32 AIGetDMABytesLeft(void);
void AIInit(u8 *stack);
void __AIDHandler(s16 interrupt, OSContext *context);
void __AICallbackStackSwitch(void *cb);
void __AI_SRC_INIT(void);

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback old_callback;
    BOOL old;

    old_callback = __AID_Callback;
    old = OSDisableInterrupts();
    __AID_Callback = callback;
    OSRestoreInterrupts(old);
    return old_callback;
}

void AIInitDMA(u32 start_addr, u32 length) {
    BOOL old = OSDisableInterrupts();

    DSP_REG[0x18] = (u16)((DSP_REG[0x18] & ~0x1FFF) | ((start_addr >> 16) & 0xFFFF));
    DSP_REG[0x19] = (u16)((DSP_REG[0x19] & ~0xFFE0) | (start_addr & 0xFFFF));
    DSP_REG[0x1B] = (u16)((DSP_REG[0x1B] & ~0x7FFF) | ((length >> 5) & 0xFFFF));

    OSRestoreInterrupts(old);
}

void AIStartDMA(void) {
    DSP_REG[0x1B] |= 0x8000;
}

void AIStopDMA(void) {
    DSP_REG[0x1B] &= ~0x8000;
}

u32 AIGetDMABytesLeft(void) {
    return (u32)((DSP_REG[0x1D] & 0x7FFF) << 5);
}

void AIInit(u8 *stack) {
    u32 busClock;
    u32 tbRate;
    u32 reg;
    BOOL old;

    if (__AI_init_flag == TRUE) {
        return;
    }

    OSRegisterVersion(__AIVersion);

    busClock = *(volatile u32 *)0x800000F8;
    tbRate = (busClock / 4) / 125000;
    bound_32KHz = (s64)((u32)(tbRate * 31524) / 8000);
    bound_48KHz = (s64)((u32)(tbRate * 42024) / 8000);
    min_wait = (s64)((u32)(tbRate * 42000) / 8000);
    max_wait = (s64)((u32)(tbRate * 63000) / 8000);
    buffer = (s64)((u32)(tbRate * 3000) / 8000);

    AI_REG[0] &= ~0x15;
    AI_REG[1] = 0;
    AI_REG[3] = 0;

    AI_REG[0] = (AI_REG[0] & ~0x20) | 0x20;

    reg = ((AI_REG[0] >> 6) & 1) ^ 1;
    if (reg != 0) {
        AI_REG[0] &= ~0x40;
        old = OSDisableInterrupts();
        __AI_SRC_INIT();
        AI_REG[0] |= 0x40;
        OSRestoreInterrupts(old);
    }

    __AID_Callback = NULL;
    __CallbackStack = stack;

    __OSSetInterruptHandler(5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __AI_init_flag = TRUE;
}

void __AIDHandler(s16 interrupt, OSContext *context) {
    OSContext tempContext;
    u16 temp;
    (void)interrupt;

    temp = DSP_REG[5];
    temp &= ~0xA0;
    temp |= 8;
    DSP_REG[5] = temp;

    OSClearContext(&tempContext);
    OSSetCurrentContext(&tempContext);

    if (__AID_Callback != NULL && !__AID_Active) {
        __AID_Active = TRUE;
        if (__CallbackStack != NULL) {
            __AICallbackStackSwitch((void *)__AID_Callback);
        } else {
            __AID_Callback();
        }
        __AID_Active = FALSE;
    }

    OSClearContext(&tempContext);
    OSSetCurrentContext(context);
}

asm void __AICallbackStackSwitch(register void *cb) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xC(r1)
    mr r31, r1
    mr r31, cb
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0(r5)
    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0(r5)
    subi r1, r1, 8
    mtlr r31
    blrl
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    lwz r1, 0(r5)
    mr r10, r1
    lwz r31, 0xC(r10)
    lwz r10, 0(r1)
    lwz r0, 4(r10)
    mr r1, r10
    mtlr r0
    blr
}

void __AI_SRC_INIT(void) {
    s64 rising_32khz = 0;
    s64 rising_48khz = 0;
    s64 diff = 0;
    s64 t1 = 0;
    BOOL done = FALSE;
    s64 temp = 0;
    u32 temp0;
    u32 temp1;
    u32 sample_counter;

    while (!done) {
        AI_REG[0] = (AI_REG[0] & ~0x20) | 0x20;
        AI_REG[0] &= ~2;
        AI_REG[0] = (AI_REG[0] & ~1) | 1;

        temp0 = AI_REG[2] & 0x7FFFFFFF;
        while (temp0 == (AI_REG[2] & 0x7FFFFFFF)) {
        }
        rising_32khz = OSGetTime();

        AI_REG[0] = (AI_REG[0] & ~2) | 2;
        AI_REG[0] = (AI_REG[0] & ~1) | 1;

        temp1 = AI_REG[2] & 0x7FFFFFFF;
        while (temp1 == (AI_REG[2] & 0x7FFFFFFF)) {
        }
        rising_48khz = OSGetTime();

        diff = rising_48khz - rising_32khz;
        AI_REG[0] &= ~2;
        AI_REG[0] &= ~1;

        if (diff < bound_32KHz - buffer) {
            temp = min_wait;
            done = TRUE;
        } else if (diff >= bound_32KHz + buffer && diff < bound_48KHz - buffer) {
            temp = max_wait;
            done = TRUE;
        } else {
            done = FALSE;
        }
    }

    t1 = rising_48khz + temp;
    while (OSGetTime() < t1) {
    }
    (void)sample_counter;
}
