#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef void (*OSErrorHandler)(u16 error, void *context, ...);
typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);
typedef struct OSShutdownFunctionInfo OSShutdownFunctionInfo;
struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    OSShutdownFunctionInfo *next;
    OSShutdownFunctionInfo *prev;
};

extern OSErrorHandler __OSErrorTable[17];

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void *__OSSetInterruptHandler(s16 interrupt, void *handler);
extern void __OSUnhandledException(u8 exception, void *context, u32 dsisr, u32 dar);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
extern void DCInvalidateRange(void *addr, u32 nBytes);

u32 func_8027523c(void);
u32 OSGetPhysicalMem2Size(void);
u32 OSGetConsoleSimulatedMem1Size(void);
u32 OSGetConsoleSimulatedMem2Size(void);
BOOL func_8027526c(BOOL final, u32 event);
static void MEMIntrruptHandler(s16 interrupt, void *context);
void ConfigMEM1_24MB(void);
void ConfigMEM1_48MB(void);
void ConfigMEM2_52MB(void);
void ConfigMEM2_56MB(void);
void ConfigMEM2_64MB(void);
void ConfigMEM2_112MB(void);
void ConfigMEM2_128MB(void);
void ConfigMEM_ES1_0(void);
void RealMode(void *addr);
static void BATConfig(void);
void __OSInitMemoryProtection(void);

static OSShutdownFunctionInfo ShutdownFunctionInfo = {
    func_8027526c,
    127,
    NULL,
    NULL,
};

u32 func_8027523c(void) {
    return *(u32 *)0x80003100;
}

u32 OSGetPhysicalMem2Size(void) {
    return *(u32 *)0x80003118;
}

u32 OSGetConsoleSimulatedMem1Size(void) {
    return *(u32 *)0x80003104;
}

u32 OSGetConsoleSimulatedMem2Size(void) {
    return *(u32 *)0x8000311C;
}

BOOL func_8027526c(BOOL final, u32 event) {
    (void)event;
    if (final) {
        *(volatile u16 *)0xCC004010 = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }
    return TRUE;
}

static void MEMIntrruptHandler(s16 interrupt, void *context) {
    u32 addr;
    u32 cause;
    volatile u16 *mi = (volatile u16 *)0xCC004000;

    (void)interrupt;
    cause = mi[15];
    addr = (((u32)mi[18] & 0x3FF) << 16) | mi[17];
    mi[16] = 0;

    if (__OSErrorTable[15] != NULL) {
        __OSErrorTable[15](15, context, cause, addr);
        return;
    }

    __OSUnhandledException(15, context, cause, addr);
}

asm void ConfigMEM1_24MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0
    addi r4, r4, 2
    lis r3, 0x8000
    addi r3, r3, 0x1FF
    lis r6, 0x100
    addi r6, r6, 2
    lis r5, 0x8100
    addi r5, r5, 0xFF
    isync
    mtdbatu 0, r7
    mtdbatl 0, r4
    mtdbatu 0, r3
    isync
    mtibatu 0, r7
    mtibatl 0, r4
    mtibatu 0, r3
    isync
    mtdbatu 2, r7
    mtdbatl 2, r6
    mtdbatu 2, r5
    isync
    mtibatu 2, r7
    mtibatl 2, r6
    mtibatu 2, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM1_48MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0
    addi r4, r4, 2
    lis r3, 0x8000
    addi r3, r3, 0x3FF
    lis r6, 0x200
    addi r6, r6, 2
    lis r5, 0x8200
    addi r5, r5, 0x1FF
    isync
    mtdbatu 0, r7
    mtdbatl 0, r4
    mtdbatu 0, r3
    isync
    mtibatu 0, r7
    mtibatl 0, r4
    mtibatu 0, r3
    isync
    mtdbatu 2, r7
    mtdbatl 2, r6
    mtdbatu 2, r5
    isync
    mtibatu 2, r7
    mtibatl 2, r6
    mtibatu 2, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM2_52MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 2
    lis r3, 0x9000
    addi r3, r3, 0x3FF
    lis r6, 0x1000
    addi r6, r6, 0x2A
    lis r5, 0xD000
    addi r5, r5, 0x7FF
    isync
    mtspr 568, r7
    mtspr 569, r4
    mtspr 568, r3
    isync
    mtspr 560, r7
    mtspr 561, r4
    mtspr 560, r3
    isync
    mtspr 570, r7
    mtspr 571, r6
    mtspr 570, r5
    isync
    mtspr 562, r7
    mtspr 563, r7
    isync
    lis r4, 0x1200
    addi r4, r4, 2
    lis r3, 0x9200
    addi r3, r3, 0x1FF
    lis r6, 0x1300
    addi r6, r6, 2
    lis r5, 0x9300
    addi r5, r5, 0x7F
    isync
    mtspr 572, r7
    mtspr 573, r4
    mtspr 572, r3
    isync
    mtspr 564, r7
    mtspr 565, r4
    mtspr 564, r3
    isync
    mtspr 574, r7
    mtspr 575, r6
    mtspr 574, r5
    isync
    mtspr 566, r7
    mtspr 567, r6
    mtspr 566, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM2_56MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 2
    lis r3, 0x9000
    addi r3, r3, 0x3FF
    lis r6, 0x1000
    addi r6, r6, 0x2A
    lis r5, 0xD000
    addi r5, r5, 0x7FF
    isync
    mtspr 568, r7
    mtspr 569, r4
    mtspr 568, r3
    isync
    mtspr 560, r7
    mtspr 561, r4
    mtspr 560, r3
    isync
    mtspr 570, r7
    mtspr 571, r6
    mtspr 570, r5
    isync
    mtspr 562, r7
    mtspr 563, r7
    isync
    lis r4, 0x1200
    addi r4, r4, 2
    lis r3, 0x9200
    addi r3, r3, 0x1FF
    lis r6, 0x1300
    addi r6, r6, 2
    lis r5, 0x9300
    addi r5, r5, 0xFF
    isync
    mtspr 572, r7
    mtspr 573, r4
    mtspr 572, r3
    isync
    mtspr 564, r7
    mtspr 565, r4
    mtspr 564, r3
    isync
    mtspr 574, r7
    mtspr 575, r6
    mtspr 574, r5
    isync
    mtspr 566, r7
    mtspr 567, r6
    mtspr 566, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM2_64MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 2
    lis r3, 0x9000
    addi r3, r3, 0x7FF
    lis r6, 0x1000
    addi r6, r6, 0x2A
    lis r5, 0xD000
    addi r5, r5, 0x7FF
    isync
    mtspr 568, r7
    mtspr 569, r4
    mtspr 568, r3
    isync
    mtspr 560, r7
    mtspr 561, r4
    mtspr 560, r3
    isync
    mtspr 570, r7
    mtspr 571, r6
    mtspr 570, r5
    isync
    mtspr 562, r7
    mtspr 563, r7
    isync
    mtspr 564, r7
    mtspr 565, r7
    isync
    mtspr 566, r7
    mtspr 567, r7
    isync
    mtspr 572, r7
    mtspr 573, r7
    isync
    mtspr 574, r7
    mtspr 575, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM2_112MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 2
    lis r3, 0x9000
    addi r3, r3, 0x7FF
    lis r6, 0x1000
    addi r6, r6, 0x2A
    lis r5, 0xD000
    addi r5, r5, 0xFFF
    isync
    mtspr 568, r7
    mtspr 569, r4
    mtspr 568, r3
    isync
    mtspr 560, r7
    mtspr 561, r4
    mtspr 560, r3
    isync
    mtspr 570, r7
    mtspr 571, r6
    mtspr 570, r5
    isync
    mtspr 562, r7
    mtspr 563, r7
    isync
    lis r4, 0x1400
    addi r4, r4, 2
    lis r3, 0x9400
    addi r3, r3, 0x3FF
    lis r6, 0x1600
    addi r6, r6, 2
    lis r5, 0x9600
    addi r5, r5, 0x1FF
    isync
    mtspr 572, r7
    mtspr 573, r4
    mtspr 572, r3
    isync
    mtspr 564, r7
    mtspr 565, r4
    mtspr 564, r3
    isync
    mtspr 574, r7
    mtspr 575, r6
    mtspr 574, r5
    isync
    mtspr 566, r7
    mtspr 567, r6
    mtspr 566, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM2_128MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 2
    lis r3, 0x9000
    addi r3, r3, 0xFFF
    lis r6, 0x1000
    addi r6, r6, 0x2A
    lis r5, 0xD000
    addi r5, r5, 0xFFF
    isync
    mtspr 568, r7
    mtspr 569, r4
    mtspr 568, r3
    isync
    mtspr 560, r7
    mtspr 561, r4
    mtspr 560, r3
    isync
    mtspr 570, r7
    mtspr 571, r6
    mtspr 570, r5
    isync
    mtspr 562, r7
    mtspr 563, r7
    isync
    mtspr 564, r7
    mtspr 565, r7
    isync
    mtspr 566, r7
    mtspr 567, r7
    isync
    mtspr 572, r7
    mtspr 573, r7
    isync
    mtspr 574, r7
    mtspr 575, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void ConfigMEM_ES1_0(void) {
    nofralloc
    li r7, 0
    lis r4, 0
    addi r4, r4, 2
    lis r3, 0x8000
    addi r3, r3, 0xFFF
    isync
    mtdbatu 0, r7
    mtdbatl 0, r4
    mtdbatu 0, r3
    isync
    mtibatu 0, r7
    mtibatl 0, r4
    mtibatu 0, r3
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

asm void RealMode(void *addr) {
    nofralloc
    clrlwi r3, r3, 2
    mtsrr0 r3
    mfmsr r3
    rlwinm r3, r3, 0, 28, 25
    mtsrr1 r3
    rfi
}

static void BATConfig(void) {
    u32 simMem1;
    u32 simMem2;
    u32 mem2End;

    if (*(u32 *)0x80003138 == 0 && (u32)func_8027523c == 0) {
        RealMode(ConfigMEM_ES1_0);
        return;
    }

    simMem1 = *(u32 *)0x80003104;
    if (simMem1 < *(u32 *)0x80003100 && simMem1 == 0x01800000) {
        DCInvalidateRange((void *)0x81800000, 0x01800000);
        *(volatile u16 *)0xCC004028 = 2;
    }

    if (simMem1 <= 0x01800000) {
        RealMode(ConfigMEM1_24MB);
    } else if (simMem1 <= 0x03000000) {
        RealMode(ConfigMEM1_48MB);
    }

    simMem2 = *(u32 *)0x8000311C;
    mem2End = *(u32 *)0x80003120;
    if (simMem2 <= 0x04000000) {
        if (mem2End <= 0x93400000) {
            RealMode(ConfigMEM2_52MB);
        } else if (mem2End <= 0x93800000) {
            RealMode(ConfigMEM2_56MB);
        } else {
            RealMode(ConfigMEM2_64MB);
        }
    } else if (simMem2 <= 0x08000000) {
        if (mem2End <= 0x97000000) {
            RealMode(ConfigMEM2_112MB);
        } else {
            RealMode(ConfigMEM2_128MB);
        }
    }
}

void __OSInitMemoryProtection(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    *(volatile u16 *)0xCC004020 = 0;
    *(volatile u16 *)0xCC004010 = 0xFF;
    __OSMaskInterrupts(0xF0000000);

    __OSSetInterruptHandler(0, MEMIntrruptHandler);
    __OSSetInterruptHandler(1, MEMIntrruptHandler);
    __OSSetInterruptHandler(2, MEMIntrruptHandler);
    __OSSetInterruptHandler(3, MEMIntrruptHandler);
    __OSSetInterruptHandler(4, MEMIntrruptHandler);

    OSRegisterShutdownFunction(&ShutdownFunctionInfo);
    BATConfig();
    __OSUnmaskInterrupts(0x08000000);
    OSRestoreInterrupts(enabled);
}
