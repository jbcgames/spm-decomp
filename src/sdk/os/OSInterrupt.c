#include <common.h>

typedef s16 __OSInterrupt;
typedef u32 OSInterruptMask;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, void *context);
typedef void (*__OSExceptionHandler)(u8 exception, void *context);

extern void *memset(void *dst, s32 val, u32 n);
extern void __OSSetExceptionHandler(u8 exception, __OSExceptionHandler handler);
extern s64 OSGetTime(void);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);
extern void OSLoadContext(void *context);

#define OS_INTERRUPTMASK_MEM_0          (0x80000000u >> 0)
#define OS_INTERRUPTMASK_MEM_1          (0x80000000u >> 1)
#define OS_INTERRUPTMASK_MEM_2          (0x80000000u >> 2)
#define OS_INTERRUPTMASK_MEM_3          (0x80000000u >> 3)
#define OS_INTERRUPTMASK_MEM_ADDRESS    (0x80000000u >> 4)
#define OS_INTERRUPTMASK_MEM            0xF8000000u
#define OS_INTERRUPTMASK_DSP_AI         (0x80000000u >> 5)
#define OS_INTERRUPTMASK_DSP_ARAM       (0x80000000u >> 6)
#define OS_INTERRUPTMASK_DSP_DSP        (0x80000000u >> 7)
#define OS_INTERRUPTMASK_DSP            0x07000000u
#define OS_INTERRUPTMASK_AI_AI          (0x80000000u >> 8)
#define OS_INTERRUPTMASK_AI             0x00800000u
#define OS_INTERRUPTMASK_EXI_0_EXI      (0x80000000u >> 9)
#define OS_INTERRUPTMASK_EXI_0_TC       (0x80000000u >> 10)
#define OS_INTERRUPTMASK_EXI_0_EXT      (0x80000000u >> 11)
#define OS_INTERRUPTMASK_EXI_0          0x00700000u
#define OS_INTERRUPTMASK_EXI_1_EXI      (0x80000000u >> 12)
#define OS_INTERRUPTMASK_EXI_1_TC       (0x80000000u >> 13)
#define OS_INTERRUPTMASK_EXI_1_EXT      (0x80000000u >> 14)
#define OS_INTERRUPTMASK_EXI_1          0x000E0000u
#define OS_INTERRUPTMASK_EXI_2_EXI      (0x80000000u >> 15)
#define OS_INTERRUPTMASK_EXI_2_TC       (0x80000000u >> 16)
#define OS_INTERRUPTMASK_EXI_2          0x00018000u
#define OS_INTERRUPTMASK_PI_CP          (0x80000000u >> 17)
#define OS_INTERRUPTMASK_PI_PE_TOKEN    (0x80000000u >> 18)
#define OS_INTERRUPTMASK_PI_PE_FINISH   (0x80000000u >> 19)
#define OS_INTERRUPTMASK_PI_SI          (0x80000000u >> 20)
#define OS_INTERRUPTMASK_PI_DI          (0x80000000u >> 21)
#define OS_INTERRUPTMASK_PI_RSW         (0x80000000u >> 22)
#define OS_INTERRUPTMASK_PI_ERROR       (0x80000000u >> 23)
#define OS_INTERRUPTMASK_PI_VI          (0x80000000u >> 24)
#define OS_INTERRUPTMASK_PI_DEBUG       (0x80000000u >> 25)
#define OS_INTERRUPTMASK_PI_HSP         (0x80000000u >> 26)
#define OS_INTERRUPTMASK_PI_ACR         (0x80000000u >> 27)
#define OS_INTERRUPTMASK_PI             0x00007FF0u

#define __MEMRegs ((volatile u16 *)0xCC004000)
#define __DSPRegs ((volatile u16 *)0xCC005000)
#define __PIRegs  ((volatile u32 *)0xCC003000)
#define __AIRegs  ((volatile u32 *)0xCD006C00)
#define __EXIRegs ((volatile u32 *)0xCD006800)

static __OSInterruptHandler *InterruptHandlerTable;

s64 __OSLastInterruptTime;
__OSInterrupt __OSLastInterrupt;
u32 __OSLastInterruptSrr0;

static const u8 InterruptPrioTable[32] = {
    0, 0, 1, 0, 0, 0, 0, 64,
    248, 0, 0, 0, 0, 0, 2, 0,
    0, 0, 0, 128, 0, 0, 0, 16,
    0, 0, 48, 0, 0, 0, 0, 32,
};

s32 OSDisableInterrupts(void);
s32 OSEnableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt);
void __OSInterruptInit(void);
u32 SetInterruptMask(OSInterruptMask mask, OSInterruptMask current);
OSInterruptMask __OSMaskInterrupts(OSInterruptMask global);
OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global);
void __OSDispatchInterrupt(u8 exception, void *context);
void ExternalInterruptHandler(u8 exception, void *context);

asm s32 OSDisableInterrupts(void) {
    nofralloc
    mfmsr r3
    rlwinm r4, r3, 0, 17, 15
    mtmsr r4
    rlwinm r3, r3, 17, 31, 31
    blr
}

asm s32 OSEnableInterrupts(void) {
    nofralloc
    mfmsr r3
    ori r4, r3, 0x8000
    mtmsr r4
    rlwinm r3, r3, 17, 31, 31
    blr
}

asm s32 OSRestoreInterrupts(register s32 level) {
    nofralloc
    cmpwi level, 0
    mfmsr r4
    beq disable
    ori r5, r4, 0x8000
    b set
disable:
    rlwinm r5, r4, 0, 17, 15
set:
    mtmsr r5
    rlwinm r3, r4, 17, 31, 31
    blr
}

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler) {
    __OSInterruptHandler oldHandler = InterruptHandlerTable[interrupt];
    InterruptHandlerTable[interrupt] = handler;
    return oldHandler;
}

__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt) {
    return InterruptHandlerTable[interrupt];
}

void __OSInterruptInit(void) {
    InterruptHandlerTable = (__OSInterruptHandler *)0x80003040;
    memset(InterruptHandlerTable, 0, 32 * sizeof(__OSInterruptHandler));
    *(OSInterruptMask *)0x800000C4 = 0;
    *(OSInterruptMask *)0x800000C8 = 0;
    __PIRegs[1] = 0xF0;
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSSetExceptionHandler(4, ExternalInterruptHandler);
}

u32 SetInterruptMask(OSInterruptMask mask, OSInterruptMask current) {
    u32 reg;

    switch (__cntlzw(mask)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        reg = 0;
        if (!(current & OS_INTERRUPTMASK_MEM_0)) reg |= 0x1;
        if (!(current & OS_INTERRUPTMASK_MEM_1)) reg |= 0x2;
        if (!(current & OS_INTERRUPTMASK_MEM_2)) reg |= 0x4;
        if (!(current & OS_INTERRUPTMASK_MEM_3)) reg |= 0x8;
        if (!(current & OS_INTERRUPTMASK_MEM_ADDRESS)) reg |= 0x10;
        __MEMRegs[14] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_MEM;
        break;
    case 5:
    case 6:
    case 7:
        reg = __DSPRegs[5];
        reg &= ~0x1F8;
        if (!(current & OS_INTERRUPTMASK_DSP_AI)) reg |= 0x10;
        if (!(current & OS_INTERRUPTMASK_DSP_ARAM)) reg |= 0x40;
        if (!(current & OS_INTERRUPTMASK_DSP_DSP)) reg |= 0x100;
        __DSPRegs[5] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_DSP;
        break;
    case 8:
        reg = __AIRegs[0];
        reg &= ~0x2C;
        if (!(current & OS_INTERRUPTMASK_AI_AI)) reg |= 0x4;
        __AIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_AI;
        break;
    case 9:
    case 10:
    case 11:
        reg = __EXIRegs[0];
        reg &= ~0x2C0F;
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXI)) reg |= 0x1;
        if (!(current & OS_INTERRUPTMASK_EXI_0_TC)) reg |= 0x4;
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXT)) reg |= 0x400;
        __EXIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_0;
        break;
    case 12:
    case 13:
    case 14:
        reg = __EXIRegs[5];
        reg &= ~0xC0F;
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXI)) reg |= 0x1;
        if (!(current & OS_INTERRUPTMASK_EXI_1_TC)) reg |= 0x4;
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXT)) reg |= 0x400;
        __EXIRegs[5] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_1;
        break;
    case 15:
    case 16:
        reg = __EXIRegs[10];
        reg &= ~0xF;
        if (!(current & OS_INTERRUPTMASK_EXI_2_EXI)) reg |= 0x1;
        if (!(current & OS_INTERRUPTMASK_EXI_2_TC)) reg |= 0x4;
        __EXIRegs[10] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_2;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        reg = 0xF0;
        if (!(current & OS_INTERRUPTMASK_PI_CP)) reg |= 0x800;
        if (!(current & OS_INTERRUPTMASK_PI_SI)) reg |= 0x8;
        if (!(current & OS_INTERRUPTMASK_PI_DI)) reg |= 0x4;
        if (!(current & OS_INTERRUPTMASK_PI_RSW)) reg |= 0x2;
        if (!(current & OS_INTERRUPTMASK_PI_ERROR)) reg |= 0x1;
        if (!(current & OS_INTERRUPTMASK_PI_VI)) reg |= 0x100;
        if (!(current & OS_INTERRUPTMASK_PI_DEBUG)) reg |= 0x1000;
        if (!(current & OS_INTERRUPTMASK_PI_PE_TOKEN)) reg |= 0x200;
        if (!(current & OS_INTERRUPTMASK_PI_PE_FINISH)) reg |= 0x400;
        if (!(current & OS_INTERRUPTMASK_PI_HSP)) reg |= 0x2000;
        if (!(current & OS_INTERRUPTMASK_PI_ACR)) reg |= 0x4000;
        __PIRegs[1] = reg;
        mask &= ~OS_INTERRUPTMASK_PI;
        break;
    default:
        break;
    }
    return mask;
}

OSInterruptMask __OSMaskInterrupts(OSInterruptMask global) {
    s32 enabled = OSDisableInterrupts();
    OSInterruptMask prev = *(OSInterruptMask *)0x800000C4;
    OSInterruptMask local = *(OSInterruptMask *)0x800000C8;
    OSInterruptMask mask = ~(prev | local) & global;

    global |= prev;
    *(OSInterruptMask *)0x800000C4 = global;
    while (mask != 0) {
        mask = SetInterruptMask(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global) {
    s32 enabled = OSDisableInterrupts();
    OSInterruptMask prev = *(OSInterruptMask *)0x800000C4;
    OSInterruptMask local = *(OSInterruptMask *)0x800000C8;
    OSInterruptMask mask = (prev & ~local) & global;

    global = prev & ~global;
    *(OSInterruptMask *)0x800000C4 = global;
    while (mask != 0) {
        mask = SetInterruptMask(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

void __OSDispatchInterrupt(u8 exception, void *context) {
    u32 intsr;
    u32 reg;
    OSInterruptMask cause;
    OSInterruptMask unmasked;
    OSInterruptMask *prio;
    __OSInterrupt interrupt;
    __OSInterruptHandler handler;

    u32 intmask;
    intsr = __PIRegs[0];
    intmask = __PIRegs[1];
    intsr &= ~0x10000;

    if (intsr == 0 || (intsr & intmask) == 0) {
        OSLoadContext(context);
    }

    cause = 0;

    if (intsr & 0x80) {
        reg = __MEMRegs[15];
        if (reg & 0x1) cause |= OS_INTERRUPTMASK_MEM_0;
        if (reg & 0x2) cause |= OS_INTERRUPTMASK_MEM_1;
        if (reg & 0x4) cause |= OS_INTERRUPTMASK_MEM_2;
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_MEM_3;
        if (reg & 0x10) cause |= OS_INTERRUPTMASK_MEM_ADDRESS;
    }

    if (intsr & 0x40) {
        reg = __DSPRegs[5];
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_DSP_AI;
        if (reg & 0x20) cause |= OS_INTERRUPTMASK_DSP_ARAM;
        if (reg & 0x80) cause |= OS_INTERRUPTMASK_DSP_DSP;
    }

    if (intsr & 0x20) {
        reg = __AIRegs[0];
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_AI_AI;
    }

    if (intsr & 0x10) {
        reg = __EXIRegs[0];
        if (reg & 0x2) cause |= OS_INTERRUPTMASK_EXI_0_EXI;
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_EXI_0_TC;
        if (reg & 0x800) cause |= OS_INTERRUPTMASK_EXI_0_EXT;

        reg = __EXIRegs[5];
        if (reg & 0x2) cause |= OS_INTERRUPTMASK_EXI_1_EXI;
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_EXI_1_TC;
        if (reg & 0x800) cause |= OS_INTERRUPTMASK_EXI_1_EXT;

        reg = __EXIRegs[10];
        if (reg & 0x2) cause |= OS_INTERRUPTMASK_EXI_2_EXI;
        if (reg & 0x8) cause |= OS_INTERRUPTMASK_EXI_2_TC;
    }

    if (intsr & 0x2000) cause |= OS_INTERRUPTMASK_PI_HSP;
    if (intsr & 0x1000) cause |= OS_INTERRUPTMASK_PI_DEBUG;
    if (intsr & 0x400) cause |= OS_INTERRUPTMASK_PI_PE_FINISH;
    if (intsr & 0x200) cause |= OS_INTERRUPTMASK_PI_PE_TOKEN;
    if (intsr & 0x100) cause |= OS_INTERRUPTMASK_PI_VI;
    if (intsr & 0x8) cause |= OS_INTERRUPTMASK_PI_SI;
    if (intsr & 0x4) cause |= OS_INTERRUPTMASK_PI_DI;
    if (intsr & 0x2) cause |= OS_INTERRUPTMASK_PI_RSW;
    if (intsr & 0x800) cause |= OS_INTERRUPTMASK_PI_CP;
    if (intsr & 0x1) cause |= OS_INTERRUPTMASK_PI_ERROR;
    if (intsr & 0x4000) cause |= OS_INTERRUPTMASK_PI_ACR;

    unmasked = cause & ~(*(OSInterruptMask *)0x800000C4 | *(OSInterruptMask *)0x800000C8);
    if (unmasked != 0) {
        for (prio = (OSInterruptMask *)InterruptPrioTable; ; prio++) {
            if (unmasked & *prio) {
                interrupt = (__OSInterrupt)__cntlzw(unmasked & *prio);
                break;
            }
        }
        handler = __OSGetInterruptHandler(interrupt);
        if (handler != NULL) {
            if (interrupt > 4) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = *((u32 *)context + 0x198 / 4);
            }
            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }

    OSLoadContext(context);
}

asm void ExternalInterruptHandler(register u8 exception, register void *context) {
    nofralloc
    stw r0, 0x0(context)
    stw r1, 0x4(context)
    stw r2, 0x8(context)
    stmw r6, 0x18(context)
    mfspr r0, GQR1
    stw r0, 0x1a8(context)
    mfspr r0, GQR2
    stw r0, 0x1ac(context)
    mfspr r0, GQR3
    stw r0, 0x1b0(context)
    mfspr r0, GQR4
    stw r0, 0x1b4(context)
    mfspr r0, GQR5
    stw r0, 0x1b8(context)
    mfspr r0, GQR6
    stw r0, 0x1bc(context)
    mfspr r0, GQR7
    stw r0, 0x1c0(context)
    stwu r1, -8(r1)
    b __OSDispatchInterrupt
}
