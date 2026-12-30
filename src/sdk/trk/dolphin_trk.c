#include <MetroTRK/trk.h>

typedef struct {
    ui8 pad0[0x8c];
    ui32 msr;
    ui8 pad1[0x8];
    BOOL isStopped;
} TRKState;

typedef struct {
    ui8 pad0[0x238];
    ui32 DBAT3U;
} TRKCPUState;

extern TRKCPUState gTRKCPUState;
extern TRKState gTRKState;
extern ui8 gTRKInterruptVectorTable[];
extern ui8 _db_stack_addr[];
extern ui8 __ArenaLo[];

extern void TRKSaveExtended1Block(void);
extern int InitMetroTRKCommTable(int hwId);
extern void TRK_main(void);
ui32 TRKTargetTranslate(ui32 addr);
extern ui32 __TRK_get_MSR(void);
extern void TRK_flush_cache(ui32 addr, ui32 len);
extern void EnableEXI2Interrupts(void);
extern DSError TRKInitializeNub(void);
extern void TRKNubWelcome(void);
extern void TRKNubMainLoop(void);
extern DSError TRKTerminateNub(void);

static ui32 lc_base;
static DSError TRK_mainError;

static const ui32 TRK_ISR_OFFSETS[15] = {
    0x0100, 0x0200, 0x0300, 0x0400, 0x0500,
    0x0600, 0x0700, 0x0800, 0x0900, 0x0c00,
    0x0d00, 0x0f00, 0x1300, 0x1400, 0x1700,
};

asm void InitMetroTRK(void) {
    nofralloc
    subi r1, r1, 4
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0(r3)
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, 4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    xori r3, r3, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    opword 0xB8030000
    li r0, 0
    mtspr 1010, r0
    mtspr 1013, r0
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable
    cmpwi r3, 1
    bne L_run_main
    lwz r4, 0x84(r3)
    mtlr r4
    opword 0xB8030000
    blr
L_run_main:
    b TRK_main
}

asm void InitMetroTRK_BBA(void) {
    nofralloc
    subi r1, r1, 4
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0(r3)
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, 4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    opword 0xB8030000
    li r0, 0
    mtspr 1010, r0
    mtspr 1013, r0
    lis r1, __ArenaLo@h
    ori r1, r1, __ArenaLo@l
    li r3, 2
    bl InitMetroTRKCommTable
    cmpwi r3, 1
    bne L_run_main_bba
    lwz r4, 0x84(r3)
    mtlr r4
    opword 0xB8030000
    blr
L_run_main_bba:
    b TRK_main
    blr
}

DSError TRKInitializeTarget(void) {
    gTRKState.isStopped = 1;
    gTRKState.msr = __TRK_get_MSR();
    lc_base = 0xe0000000;
    return 0;
}

void __TRK_copy_vectors(void) {
    ui32 r3 = lc_base;
    ui32* isrMaskPtr;
    int i;
    ui32 isrMask;

    if (r3 <= 0x44 && (r3 + 0x4000) > 0x44 && (gTRKCPUState.DBAT3U & 3) != 0) {
        isrMaskPtr = (ui32*)0x44;
    } else {
        isrMaskPtr = (ui32*)0x80000044;
    }

    isrMask = *isrMaskPtr;
    for (i = 0; i <= 14; i++) {
        if ((isrMask & (1 << i)) != 0 && i != 4) {
            ui32 offset = TRK_ISR_OFFSETS[i];
            ui32 dst = TRKTargetTranslate(offset);
            TRK_memcpy((void*)dst, gTRKInterruptVectorTable + offset, 0x100);
            TRK_flush_cache(dst, 0x100);
        }
    }
}

ui32 TRKTargetTranslate(ui32 addr) {
    if (addr >= lc_base && addr < lc_base + 0x4000 && (gTRKCPUState.DBAT3U & 3) != 0) {
        return addr;
    }
    if (addr >= 0x7e000000 && addr <= 0x80000000) {
        return addr;
    }
    return (addr & 0x3fffffff) | 0x80000000;
}

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}

void TRK_main(void) {
    TRK_mainError = TRKInitializeNub();
    if (TRK_mainError == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    TRK_mainError = TRKTerminateNub();
}
