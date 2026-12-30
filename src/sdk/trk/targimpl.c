#include <MetroTRK/trk.h>

typedef struct {
    ui32 start;
    ui32 end;
    BOOL readable;
    BOOL writable;
} TRKMemMapEntry;

typedef struct {
    ui32 GPR[32];
    ui32 PC;
    ui32 LR;
    ui32 CR;
    ui32 CTR;
    ui32 XER;
    ui8 pad_94[0x114];
    ui32 Extended1[97];
    ui8 pad_32c[0x100];
    ui32 savedLR;
} TRKCPUState;

typedef struct {
    ui32 GPR[32];
    ui32 LR;
    ui32 CTR;
    ui32 XER;
    ui32 MSR;
    ui32 DAR;
    ui32 DSISR;
    BOOL isStopped;
    BOOL inputActivated;
    volatile ui8* inputPendingPtr;
} TRKState;

typedef struct {
    ui32 srr0;
    ui32 pad4;
    ui16 exceptionID;
    ui16 padA;
    ui8 inTRK;
    ui8 exceptionDetected;
    ui8 padE[2];
} TRKExceptionStatus;

typedef struct {
    BOOL active;
    int type;
    ui32 count;
    ui32 rangeStart;
    ui32 rangeEnd;
} TRKStepStatus;

typedef struct {
    ui32 GPR[32];
    ui32 PC;
    ui32 LR;
    ui32 CR;
    ui32 CTR;
    ui32 XER;
} TRKSaveState;

extern TRKCPUState gTRKCPUState;
extern TRKState gTRKState;
extern TRKSaveState gTRKSaveState;
extern ui8 gTRKRestoreFlags[2];

extern void TRKUARTInterruptHandler(void);
extern void TRKSaveExtended1Block(void);
extern void TRKRestoreExtended1Block(void);
extern void TRK_flush_cache(ui32 addr, ui32 len);
extern ui32 TRKTargetTranslate(ui32 addr);
extern DSError TRKDoNotifyStopped(ui8 cmd);
extern DSError HandleOpenFileSupportRequest(const char* path, ui8 mode, ui32* handle, ui32* ioResult);
extern DSError HandleCloseFileSupportRequest(ui32 handle, ui32* ioResult);
extern DSError HandlePositionFileSupportRequest(ui32 handle, ui32* offset, ui8 mode, ui32* ioResult);
extern DSError TRKSuppAccessFile(ui32 handle, ui8* data, ui32* count, ui32* ioResult, BOOL needReply, BOOL read);

void TRKExceptionHandler(void);
void TRKInterruptHandlerEnableInterrupts(void);
void TRKPostInterruptEvent(void);
DSError TRKTargetReadInstruction(ui32* data, ui32 addr);
DSError TRKTargetAccessMemory(void* data, ui32 start, ui32* length, ui32 accessType, BOOL read);
DSError TRKValidMemory32(const void* addr, ui32 length, int readWrite);

static ui16 TRK_saved_exceptionID;
static ui32 gTRKScratch;

static TRKExceptionStatus gTRKExceptionStatus = { 0, 0, 0, 0, 1, 0, { 0, 0 } };
static TRKStepStatus gTRKStepStatus = { 0, 0, 0, 0, 0 };

static const TRKMemMapEntry gTRKMemMap[1] = {
    { 0x00000000, 0xFFFFFFFF, 1, 1 }
};

asm ui32 __TRK_get_MSR(void) {
    nofralloc
    mfmsr r3
    blr
}

asm void __TRK_set_MSR(ui32 msr) {
    nofralloc
    mtmsr r3
    blr
}

asm void TRK_ppc_memcpy(void* dst, const void* src, ui32 n, ui32 dstMSR, ui32 srcMSR) {
    nofralloc
    mfmsr r8
    li r10, 0
L_loop:
    cmpw r10, r5
    beq L_done
    mtmsr r7
    sync
    lbzx r9, r10, r4
    mtmsr r6
    sync
    stbx r9, r10, r3
    addi r10, r10, 1
    b L_loop
L_done:
    mtmsr r8
    sync
    blr
}

asm void TRKInterruptHandler(void) {
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0x8c(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    sth r3, 0(r2)
    cmpwi r3, 0x500
    bne L_not_ext
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq L_rfi
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 1
    beq L_rfi
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, 0x9c(r2)
    b L_not_ext
L_rfi:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, 0x88(r2)
    mtcrf 255, r3
    lwz r3, 0xc(r2)
    lwz r2, 0x8(r2)
    rfi
L_not_ext:
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    lhz r3, 0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, 0(r2)
    stw r1, 4(r2)
    mfsprg r0, 1
    stw r0, 8(r2)
    sth r3, 0x2f8(r2)
    sth r3, 0x2fa(r2)
    mfsprg r0, 2
    stw r0, 0xc(r2)
    stmw r4, 0x10(r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, 0x80(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, 0xc(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    b TRKPostInterruptEvent
}

asm void TRKExceptionHandler(void) {
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, 8(r2)
    mfsrr0 r3
    stw r3, 0(r2)
    lhz r3, 8(r2)
    cmpwi r3, 0x200
    beq L_skip
    cmpwi r3, 0x300
    beq L_skip
    cmpwi r3, 0x400
    beq L_skip
    cmpwi r3, 0x600
    beq L_skip
    cmpwi r3, 0x700
    beq L_skip
    cmpwi r3, 0x800
    beq L_skip
    cmpwi r3, 0x1000
    beq L_skip
    cmpwi r3, 0x1100
    beq L_skip
    cmpwi r3, 0x1200
    beq L_skip
    cmpwi r3, 0x1300
    beq L_skip
    b L_done
L_skip:
    mfsrr0 r3
    addi r3, r3, 4
    mtsrr0 r3
L_done:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, 0xd(r2)
    mfsprg r3, 3
    mtcrf 255, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
}

asm void TRKSwapAndGo(void) {
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, 0(r3)
    mfmsr r0
    stw r0, 0x8c(r3)
    mflr r0
    stw r0, 0x80(r3)
    mfctr r0
    stw r0, 0x84(r3)
    mfxer r0
    stw r0, 0x88(r3)
    mfdsisr r0
    stw r0, 0x94(r3)
    mfdar r0
    stw r0, 0x90(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq L_go
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, 0x9c(r2)
    b TRKInterruptHandlerEnableInterrupts
L_go:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0
    stb r3, 0xc(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, 0x80(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 255, r29
    mtctr r30
    mtxer r31
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    rfi
}

asm void TRKInterruptHandlerEnableInterrupts(void) {
    nofralloc
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    b TRKPostInterruptEvent
}

asm void ReadFPSCR(ui64* out) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    mffs f31
    stfd f31, 0(r3)
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}

asm void WriteFPSCR(ui64* in) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    lfd f31, 0(r3)
    mtfsf 255, f31
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}

void TRKTargetSetInputPendingPtr(volatile ui8* ptr) {
    gTRKState.inputPendingPtr = ptr;
}

DSError TRKTargetStop(void) {
    gTRKState.isStopped = 1;
    return 0;
}

void TRKTargetSetStopped(BOOL stopped) {
    gTRKState.isStopped = stopped;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

DSError TRKTargetSupportRequest(void) {
    DSError error;
    ui32* countPtr;
    int command;
    int ioResult;
    ui32 length;
    TRKEvent event;

    command = (int)gTRKCPUState.GPR[3];
    if (command != 0xd1 && command != 0xd0 && command != 0xd2 && command != 0xd3 && command != 0xd4) {
        TRKConstructEvent(&event, 4);
        TRKPostEvent(&event);
        return 0;
    }

    if (command == 0xd2) {
        error = HandleOpenFileSupportRequest(
            (const char*)gTRKCPUState.GPR[4],
            (ui8)gTRKCPUState.GPR[5],
            (ui32*)gTRKCPUState.GPR[6],
            (ui32*)&ioResult
        );
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.GPR[3] = (ui32)ioResult;
    } else if (command == 0xd3) {
        error = HandleCloseFileSupportRequest(gTRKCPUState.GPR[4], (ui32*)&ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.GPR[3] = (ui32)ioResult;
    } else if (command == 0xd4) {
        length = *(ui32*)gTRKCPUState.GPR[5];
        error = HandlePositionFileSupportRequest(
            gTRKCPUState.GPR[4],
            &length,
            (ui8)gTRKCPUState.GPR[6],
            (ui32*)&ioResult
        );
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.GPR[3] = (ui32)ioResult;
        *(ui32*)gTRKCPUState.GPR[5] = length;
    } else {
        countPtr = (ui32*)gTRKCPUState.GPR[5];
        error = TRKSuppAccessFile(
            gTRKCPUState.GPR[4],
            (ui8*)gTRKCPUState.GPR[6],
            countPtr,
            (ui32*)&ioResult,
            1,
            command == 0xd1
        );
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.GPR[3] = (ui32)ioResult;
        if (command == 0xd1) {
            TRK_flush_cache(gTRKCPUState.GPR[6], *countPtr);
        }
    }

    gTRKCPUState.PC += 4;
    return error;
}

ui32 TRKTargetGetPC(void) {
    return gTRKCPUState.PC;
}

static inline void TRKTargetDoStep(void) {
    gTRKStepStatus.active = 1;
    gTRKCPUState.Extended1[20] |= 0x400;
    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }
    gTRKState.isStopped = 0;
}

DSError TRKTargetStepOutOfRange(ui32 rangeStart, ui32 rangeEnd, BOOL stepOver) {
    if (stepOver) {
        return 0x703;
    }
    gTRKStepStatus.type = 1;
    gTRKStepStatus.rangeStart = rangeStart;
    gTRKStepStatus.rangeEnd = rangeEnd;
    gTRKStepStatus.active = 1;
    gTRKCPUState.Extended1[20] |= 0x400;
    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }
    gTRKState.isStopped = 0;
    return 0;
}

DSError TRKTargetSingleStep(ui32 count, BOOL stepOver) {
    if (stepOver) {
        return 0x703;
    }
    gTRKStepStatus.type = 0;
    gTRKStepStatus.count = count;
    gTRKStepStatus.active = 1;
    gTRKCPUState.Extended1[20] |= 0x400;
    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }
    gTRKState.isStopped = 0;
    return 0;
}

DSError TRKTargetAddExceptionInfo(TRKBuffer* b) {
    ui8 buf[0x40];
    ui32 instr;

    TRK_memset(buf, 0, 0x40);
    *(ui32*)(buf + 0) = 0x40;
    buf[4] = 0x91;
    *(ui32*)(buf + 8) = gTRKExceptionStatus.srr0;
    TRKTargetReadInstruction(&instr, gTRKExceptionStatus.srr0);
    *(ui32*)(buf + 12) = instr;
    *(ui32*)(buf + 16) = gTRKExceptionStatus.exceptionID;
    return TRKAppendBuffer_ui8(b, buf, 0x40);
}

DSError TRKTargetAddStopInfo(TRKBuffer* b) {
    ui8 buf[0x40];
    ui32 instr;

    TRK_memset(buf, 0, 0x40);
    *(ui32*)(buf + 0) = 0x40;
    buf[4] = 0x90;
    *(ui32*)(buf + 8) = gTRKCPUState.PC;
    TRKTargetReadInstruction(&instr, gTRKCPUState.PC);
    *(ui32*)(buf + 12) = instr;
    *(ui32*)(buf + 16) = *(ui32*)((ui8*)&gTRKCPUState + 0x2f8) & 0xFFFF;
    return TRKAppendBuffer_ui8(b, buf, 0x40);
}

static BOOL TRKTargetCheckStep(void) {
    BOOL done = 1;
    gTRKCPUState.Extended1[20] &= ~0x400;
    if (gTRKStepStatus.active) {
        if ((*(ui32*)((ui8*)&gTRKCPUState + 0x2f8) & 0xFFFF) == 0xd00) {
            switch (gTRKStepStatus.type) {
            case 0:
                if (gTRKStepStatus.count != 0) {
                    done = 0;
                }
                break;
            case 1:
                if (gTRKCPUState.PC >= gTRKStepStatus.rangeStart && gTRKCPUState.PC <= gTRKStepStatus.rangeEnd) {
                    done = 0;
                }
                break;
            }
        }
    }
    if (done) {
        gTRKStepStatus.active = 0;
    } else {
        TRKTargetDoStep();
    }
    return done;
}

DSError TRKTargetInterrupt(TRKEvent* event) {
    DSError error = 0;

    switch (event->eventType) {
    case 3:
    case 4:
        if (gTRKStepStatus.active) {
            TRKTargetCheckStep();
        }
        if (!gTRKStepStatus.active) {
            gTRKState.isStopped = 1;
            error = TRKDoNotifyStopped(0x90);
        }
        break;
    }
    return error;
}

void TRKPostInterruptEvent(void) {
    TRKEvent event;
    NubEventType eventType;
    ui32 instr;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = 0;
        return;
    }

    switch (*(ui32*)((ui8*)&gTRKCPUState + 0x2f8) & 0xFFFF) {
    case 0x700:
    case 0xd00:
        TRKTargetReadInstruction(&instr, gTRKCPUState.PC);
        if (instr == 0x0FE00000) {
            eventType = 5;
        } else {
            eventType = 3;
        }
        break;
    default:
        eventType = 4;
        break;
    }

    TRKConstructEvent(&event, eventType);
    TRKPostEvent(&event);
}

static void TRKTargetAccessSPR(ui32* val, ui32 spr, BOOL read) {
    ui32 code[10] = {
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000,
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000
    };
    ui32 sprEnc = ((spr & 0x1f) << 16) | ((spr & 0x3e0) << 6);

    if (read) {
        code[0] = 0x7c8002a6 | sprEnc;
        code[1] = 0x90830000;
    } else {
        code[0] = 0x80830000;
        code[1] = 0x7c8003a6 | sprEnc;
    }
    code[9] = 0x4e800020;
    TRK_flush_cache((ui32)code, sizeof(code));
    ((void (*)(ui32*, ui32*))code)(val, &gTRKScratch);
}

static void TRKTargetAccessPS(ui64* val, ui32 reg, BOOL read) {
    ui32 code[10] = {
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000,
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000
    };
    if (read) {
        code[0] = (reg << 21) | 0xf0030000;
    } else {
        code[0] = (reg << 21) | 0xe0030000;
    }
    code[9] = 0x4e800020;
    TRK_flush_cache((ui32)code, sizeof(code));
    ((void (*)(ui64*, ui32*))code)(val, &gTRKScratch);
}

static DSError TRKTargetAccessFPReg(ui64* val, ui32 reg, BOOL read) {
    DSError error = 0;
    ui32 code[10] = {
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000,
        0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000
    };
    if (reg < 32) {
        if (read) {
            code[0] = (reg << 21) | 0xd8030000;
        } else {
            code[0] = (reg << 21) | 0xc8030000;
        }
        code[9] = 0x4e800020;
        TRK_flush_cache((ui32)code, sizeof(code));
        ((void (*)(ui64*, ui32*))code)(val, &gTRKScratch);
        error = 0;
    } else if (reg == 32) {
        if (read) {
            ReadFPSCR(val);
        } else {
            WriteFPSCR(val);
        }
        *val &= 0xFFFFFFFFULL;
    } else if (reg == 33) {
        if (!read) {
            *(ui32*)val = ((ui32*)val)[1];
        }
        TRKTargetAccessSPR((ui32*)val, 1022, read);
        error = 0;
        if (read) {
            *val = (ui64)(*(ui32*)val) & 0xFFFFFFFFULL;
        }
    }
    return error;
}

DSError TRKTargetAccessExtended2(ui32 firstRegister, ui32 lastRegister, TRKBuffer* b, ui32* length, BOOL read) {
    TRKExceptionStatus savedException;
    ui32 val[2];
    ui32 value;
    DSError error;
    ui32 reg;

    if (lastRegister > 31) {
        return 0x701;
    }

    savedException = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    TRKTargetAccessSPR(&value, 920, 1);
    value |= 0xA0000000;
    TRKTargetAccessSPR(&value, 920, 0);

    value = 0;
    TRKTargetAccessSPR(&value, 912, 0);

    *length = 0;
    error = 0;
    for (reg = firstRegister; reg <= lastRegister && error == 0; reg++) {
        if (read) {
            TRKTargetAccessPS((ui64*)val, reg, read);
            error = TRKAppendBuffer1_ui64(b, *(ui64*)val);
        } else {
            TRKReadBuffer1_ui64(b, (ui64*)val);
            TRKTargetAccessPS((ui64*)val, reg, read);
            error = 0;
        }
        *length += 8;
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = savedException;
    return error;
}

DSError TRKTargetAccessExtended1(ui32 firstRegister, ui32 lastRegister, TRKBuffer* b, ui32* length, BOOL read) {
    TRKExceptionStatus savedException;
    DSError error;
    ui32 count;
    ui32* data;

    if (lastRegister > 0x60) {
        return 0x701;
    }

    savedException = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    *length = 0;
    if (firstRegister <= lastRegister) {
        count = lastRegister - firstRegister + 1;
        *length += count * 4;
        data = &gTRKCPUState.Extended1[firstRegister];
        if (read) {
            error = TRKAppendBuffer_ui32(b, data, count);
        } else {
            if (data <= &gTRKCPUState.Extended1[17] && (data + count - 1) >= &gTRKCPUState.Extended1[16]) {
                gTRKRestoreFlags[0] = 1;
            }
            if (data <= &gTRKCPUState.Extended1[52] && (data + count - 1) >= &gTRKCPUState.Extended1[52]) {
                gTRKRestoreFlags[1] = 1;
            }
            error = TRKReadBuffer_ui32(b, data, count);
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = savedException;
    return error;
}

DSError TRKTargetAccessFP(ui32 firstRegister, ui32 lastRegister, TRKBuffer* b, ui32* length, BOOL read) {
    TRKExceptionStatus savedException;
    DSError error;
    ui32 reg;
    ui64 val;

    if (lastRegister > 33) {
        return 0x701;
    }

    savedException = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    __TRK_set_MSR(__TRK_get_MSR() | 0x2000);

    *length = 0;
    error = 0;
    for (reg = firstRegister; reg <= lastRegister && error == 0; reg++) {
        if (read) {
            TRKTargetAccessFPReg(&val, reg, read);
            error = TRKAppendBuffer1_ui64(b, val);
        } else {
            TRKReadBuffer1_ui64(b, &val);
            error = TRKTargetAccessFPReg(&val, reg, read);
        }
        *length += 8;
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = savedException;
    return error;
}

DSError TRKTargetAccessDefault(ui32 firstRegister, ui32 lastRegister, TRKBuffer* b, ui32* length, BOOL read) {
    TRKExceptionStatus savedException;
    DSError error;
    ui32 count;
    ui32* data;

    if (lastRegister > 36) {
        return 0x701;
    }

    savedException = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    count = lastRegister - firstRegister + 1;
    *length = count * 4;
    data = &gTRKCPUState.GPR[firstRegister];

    if (read) {
        error = TRKAppendBuffer_ui32(b, data, count);
    } else {
        error = TRKReadBuffer_ui32(b, data, count);
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = savedException;
    return error;
}

DSError TRKTargetReadInstruction(ui32* data, ui32 addr) {
    DSError error;
    ui32 length = 4;

    error = TRKTargetAccessMemory(data, addr, &length, 0, 1);
    if (error == 0 && length != 4) {
        error = 0x700;
    }
    return error;
}

DSError TRKTargetAccessMemory(void* data, ui32 start, ui32* length, ui32 accessType, BOOL read) {
    TRKExceptionStatus savedException;
    DSError error;
    ui32 addr;
    ui32 msr;
    ui32 targetMSR;

    savedException = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    addr = TRKTargetTranslate(start);
    error = TRKValidMemory32((const void*)addr, *length, read ? 0 : 1);
    if (error != 0) {
        *length = 0;
    } else {
        msr = __TRK_get_MSR();
        targetMSR = msr | (gTRKCPUState.Extended1[20] & 0x10);
        if (read) {
            TRK_ppc_memcpy(data, (const void*)addr, *length, msr, targetMSR);
        } else {
            TRK_ppc_memcpy((void*)addr, data, *length, targetMSR, msr);
            TRK_flush_cache(addr, *length);
            if (start != addr) {
                TRK_flush_cache(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = savedException;
    return error;
}

DSError TRKValidMemory32(const void* addr, ui32 length, int readWrite) {
    DSError err;
    const ui8* start = (const ui8*)addr;
    const ui8* end = (const ui8*)((ui32)addr + length - 1);
    int i;

    err = 0x700;
    if (end < start) {
        return 0x700;
    }

    for (i = 0; i < 1; i++) {
        if (start <= (const ui8*)gTRKMemMap[i].end && end >= (const ui8*)gTRKMemMap[i].start) {
            if ((readWrite == 0 && !gTRKMemMap[i].readable) || (readWrite == 1 && !gTRKMemMap[i].writable)) {
                err = 0x700;
            } else {
                err = 0;
                if (start < (const ui8*)gTRKMemMap[i].start) {
                    err = TRKValidMemory32(start, (ui32)((const ui8*)gTRKMemMap[i].start - start), readWrite);
                }
                if (err == 0 && end > (const ui8*)gTRKMemMap[i].end) {
                    err = TRKValidMemory32((const ui8*)gTRKMemMap[i].end + 1, (ui32)(end - (const ui8*)gTRKMemMap[i].end), readWrite);
                }
            }
            break;
        }
    }

    return err;
}
