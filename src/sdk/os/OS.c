#include <common.h>
#include <msl/string.h>

typedef struct OSBootInfo {
    u8 pad0[0x2c];
    u32 consoleType;
    void* arenaLo;
    void* arenaHi;
} OSBootInfo;

typedef struct OSIOSRev {
    u8 reserved;
    u8 major;
    u8 minor;
    u8 micro;
    u8 month;
    u8 date;
    u16 year;
} OSIOSRev;

typedef struct OSExecParams {
    s32 valid;
    u32 restartCode;
    u32 bootDol;
    void* regionStart;
    void* regionEnd;
    s32 argsUseDefault;
    void* argsAddr;
} OSExecParams;

typedef void (*OSExceptionHandler)(u8 exception, void* context);

extern u8 __ArenaLo[];
extern u8 __ArenaHi[];
extern u8 _stack_addr[];

extern void OSReport(const char* fmt, ...);
extern void OSPanic(const char* file, s32 line, const char* fmt, ...);
extern void DBPrintf(const char* fmt, ...);
extern s32 OSDisableInterrupts(void);
extern s32 OSEnableInterrupts(void);
extern u32 OSGetResetCode(void);
extern void* OSGetArenaLo(void);
extern void* OSGetArenaHi(void);
extern void* OSGetMEM1ArenaLo(void);
extern void* OSGetMEM1ArenaHi(void);
extern void* OSGetMEM2ArenaLo(void);
extern void* OSGetMEM2ArenaHi(void);
extern void OSSetMEM1ArenaLo(void* addr);
extern void OSSetMEM1ArenaHi(void* addr);
extern void OSSetMEM2ArenaLo(void* addr);
extern void OSSetMEM2ArenaHi(void* addr);
extern u32 OSGetPhysicalMem2Size(void);
extern u32 OSGetConsoleSimulatedMem1Size(void);
extern u32 OSGetConsoleSimulatedMem2Size(void);
extern void DCZeroRange(void* addr, u32 nBytes);
extern void DCFlushRange(void* addr, u32 nBytes);
extern void DCFlushRangeNoSync(void* addr, u32 nBytes);
extern void DCInvalidateRange(void* addr, u32 nBytes);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern void ICFlashInvalidate(void);
extern s64 __OSGetSystemTime(void);
extern void __OSGetExecParams(OSExecParams* params);
extern void PPCMtmmcr0(u32 val);
extern void PPCMtmmcr1(u32 val);
extern void PPCMtpmc1(u32 val);
extern void PPCMtpmc2(u32 val);
extern void PPCMtpmc3(u32 val);
extern void PPCMtpmc4(u32 val);
extern void PPCMthid4(u32 val);
extern void PPCDisableSpeculation(void);
extern void PPCSetFpNonIEEEMode(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 val);
extern void __OSInitIPCBuffer(void);
extern void __OSInitSystemCall(void);
extern void __OSInitAlarm(void);
extern void __OSModuleInit(void);
extern void __OSInterruptInit(void);
extern void __OSContextInit(void);
extern void __OSCacheInit(void);
extern void EXIInit(void);
extern void SIInit(void);
extern void __OSInitSram(void);
extern void __OSThreadInit(void);
extern void __OSInitAudioSystem(void);
extern void __OSInitMemoryProtection(void);
extern void EnableMetroTRKInterrupts(void);
extern void IPCCltInit(void);
extern void __OSInitSTM(void);
extern void SCInit(void);
extern u32 SCCheckStatus(void);
extern void __OSInitNet(void);
extern void DVDInit(void);
extern s32 DVDInquiryAsync(void* block, void* info, void (*cb)(s32, void*));
extern void __OSStartPlayRecord(void);
extern s32 __DBIsExceptionMarked(u8 exception);
extern void __OSUnhandledException(u8 exception, void* context, u32 dsisr, u32 dar);

extern s64 __OSStartTime;
extern u32 __DVDLongFileNameFlag;
extern u32 __PADSpec;
extern s32 __OSInIPL;
extern s32 __OSInNandBoot;
extern s32 __OSInReboot;
extern s32 __OSIsGcam;
extern OSExecParams __OSRebootParams;
extern u8 lbl_805381e0[];
extern u8 lbl_80538200[];

static const char* __OSVersion = "<< RVL_SDK - OS \trelease build: Apr 24 2007 11:50:47 (0x4199_60831) >>";
static const char* lbl_805ae240 = "HAEA";

static OSBootInfo* BootInfo_805AEB00;
static u32* BI2DebugFlag_805AEAFC;
static u32 BI2DebugFlagHolder_805AEAF8;
static char lbl_805aeaf0[8];
static f64 ZeroF_805AEAE8;
static f64 ZeroPS_805AEAE0;
static OSExceptionHandler* OSExceptionTable_805AEAD8;
static s32 AreWeInitialized_805AEAD4;

void __OSFPRInit(void);
void __OSGetIOSRev(OSIOSRev* rev);
u32 OSGetConsoleType(void);
static void ClearArena(void);
static void ClearMEM2Arena(void);
static void InquiryCallback(s32 result, void* block);
void ReportOSInfo_8026E59C(void);
void OSInit(void);
static void OSExceptionInit(void);
static void __OSDBIntegrator(void);
void func_8026eed4(void);
OSExceptionHandler __OSSetExceptionHandler(u8 exception, OSExceptionHandler handler);
OSExceptionHandler __OSGetExceptionHandler(u8 exception);
static void OSExceptionVector(void);
void OSDefaultExceptionHandler(u8 exception, void* context);
void __OSPSInit(void);
u32 __OSGetDIConfig(void);
void OSRegisterVersion(const char* id);
const char* OSGetAppGamename(void);
u8 OSGetAppType(void);

extern void __OSDBINTSTART(void);
extern void __OSDBINTEND(void);
extern void __OSDBJUMPEND(void);
extern void __OSEVStart(void);
extern void __OSEVEnd(void);
extern void __OSEVSetNumber(void);
extern void __DBVECTOR(void);

asm void __OSFPRInit(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x2000
    mtmsr r3
    mfspr r3, 920
    rlwinm. r3, r3, 3, 31, 31
    beq _no_ps
    lis r3, ZeroPS_805AEAE0@ha
    addi r3, r3, ZeroPS_805AEAE0@l
    psq_l f0, 0(r3), 0, 0
    ps_mr f1, f0
    ps_mr f2, f0
    ps_mr f3, f0
    ps_mr f4, f0
    ps_mr f5, f0
    ps_mr f6, f0
    ps_mr f7, f0
    ps_mr f8, f0
    ps_mr f9, f0
    ps_mr f10, f0
    ps_mr f11, f0
    ps_mr f12, f0
    ps_mr f13, f0
    ps_mr f14, f0
    ps_mr f15, f0
    ps_mr f16, f0
    ps_mr f17, f0
    ps_mr f18, f0
    ps_mr f19, f0
    ps_mr f20, f0
    ps_mr f21, f0
    ps_mr f22, f0
    ps_mr f23, f0
    ps_mr f24, f0
    ps_mr f25, f0
    ps_mr f26, f0
    ps_mr f27, f0
    ps_mr f28, f0
    ps_mr f29, f0
    ps_mr f30, f0
    ps_mr f31, f0
_no_ps:
    lfd f0, ZeroF_805AEAE8
    fmr f1, f0
    fmr f2, f0
    fmr f3, f0
    fmr f4, f0
    fmr f5, f0
    fmr f6, f0
    fmr f7, f0
    fmr f8, f0
    fmr f9, f0
    fmr f10, f0
    fmr f11, f0
    fmr f12, f0
    fmr f13, f0
    fmr f14, f0
    fmr f15, f0
    fmr f16, f0
    fmr f17, f0
    fmr f18, f0
    fmr f19, f0
    fmr f20, f0
    fmr f21, f0
    fmr f22, f0
    fmr f23, f0
    fmr f24, f0
    fmr f25, f0
    fmr f26, f0
    fmr f27, f0
    fmr f28, f0
    fmr f29, f0
    fmr f30, f0
    fmr f31, f0
    mtfsf 0xff, f0
    blr
}

void __OSGetIOSRev(OSIOSRev* rev) {
    u32 rev0 = *(u32*)0xC0003140;
    u32 rev1 = *(u32*)0xC0003144;

    rev->reserved = (u8)((rev0 >> 24) & 0xff);
    rev->major = (u8)((rev0 >> 16) & 0xff);
    rev->minor = (u8)((rev0 >> 8) & 0xff);
    rev->micro = (u8)(rev0 & 0xff);
    rev->month = (u8)(((rev1 >> 20) & 0xf) * 10 + ((rev1 >> 16) & 0xf));
    rev->date = (u8)(((rev1 >> 12) & 0xf) * 10 + ((rev1 >> 8) & 0xf));
    rev->year = (u16)(((rev1 >> 4) & 0xf) * 10 + (rev1 & 0xf) + 2000);
}

u32 OSGetConsoleType(void) {
    u32 hw;
    u32 mem2;

    if (BootInfo_805AEB00 == NULL || BootInfo_805AEB00->consoleType == 0) {
        return 0x10000002;
    }

    hw = *(u32*)0x80003138;
    if ((*(volatile u16*)0x800030E6) & 0x8000) {
        switch ((*(volatile u16*)0x800030E6) & ~0x8000) {
            case 2:
            case 3:
            case 0x203:
                switch (hw) {
                    case 0: return 0x10;
                    case 1: return 0x11;
                    case 2: return 0x12;
                    case 0x10: return 0x20;
                    case 0x11: return 0x21;
                    default:
                        if (hw > 0x11) {
                            return 0x21;
                        }
                        break;
                }
            case 0x201:
            case 0x202:
                switch (hw) {
                    case 0: return 0x10000010;
                    case 1: return 0x10000011;
                    case 2: return 0x10000012;
                    case 0x10: return 0x10000020;
                    case 0x11: return 0x10000021;
                    default:
                        if (hw > 0x11) {
                            return 0x10000021;
                        }
                        break;
                }
                break;
        }
    }

    mem2 = OSGetPhysicalMem2Size();
    switch (hw) {
        case 0: return (mem2 == 0x04000000) ? 0x10U : 0x10000010U;
        case 1: return (mem2 == 0x04000000) ? 0x11U : 0x10000011U;
        case 2: return (mem2 == 0x04000000) ? 0x12U : 0x10000012U;
        case 0x10: return (mem2 == 0x04000000) ? 0x20U : 0x10000020U;
        case 0x11: return (mem2 == 0x04000000) ? 0x21U : 0x10000021U;
        default:
            if (hw > 0x11) {
                return (mem2 == 0x04000000) ? 0x21U : 0x10000021U;
            }
            break;
    }

    return BootInfo_805AEB00->consoleType;
}

static inline void ClearRange(u32 sz, void* addr) {
    if (sz != 0) {
        memset(addr, 0, sz);
    }
}

static void ClearArena(void) {
    void* lo;
    void* hi;
    if ((OSGetResetCode() & 0x80000000) == 0) {
        lo = OSGetArenaLo();
        hi = OSGetArenaHi();
        if (lo < hi) {
            ClearRange((u32)hi - (u32)lo, lo);
        }
    } else if (__OSRebootParams.regionStart == NULL && __OSRebootParams.regionEnd == NULL) {
        lo = OSGetArenaLo();
        hi = OSGetArenaHi();
        if (lo < hi) {
            ClearRange((u32)hi - (u32)lo, lo);
        }
    } else {
        lo = OSGetArenaLo();
        hi = OSGetArenaHi();
        if ((u32)lo < (u32)__OSRebootParams.regionStart) {
            ClearRange((u32)__OSRebootParams.regionStart - (u32)lo, lo);
        }
        if ((u32)__OSRebootParams.regionEnd < (u32)hi) {
            ClearRange((u32)hi - (u32)__OSRebootParams.regionEnd, __OSRebootParams.regionEnd);
        }
    }
}

static void ClearMEM2Arena(void) {
    void* lo;
    void* hi;
    if ((OSGetResetCode() & 0x80000000) == 0) {
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        if (lo < hi) {
            ClearRange((u32)hi - (u32)lo, lo);
        }
    } else if (__OSRebootParams.regionStart == NULL && __OSRebootParams.regionEnd == NULL) {
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        if (lo < hi) {
            ClearRange((u32)hi - (u32)lo, lo);
        }
    } else {
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        if ((u32)lo < (u32)__OSRebootParams.regionStart) {
            ClearRange((u32)__OSRebootParams.regionStart - (u32)lo, lo);
        }
        if ((u32)__OSRebootParams.regionEnd < (u32)hi) {
            ClearRange((u32)hi - (u32)__OSRebootParams.regionEnd, __OSRebootParams.regionEnd);
        }
    }
}

static void InquiryCallback(s32 result, void* block) {
    (void)result;
    switch (*(s32*)((u8*)block + 0xc)) {
        case 0:
            *(volatile u16*)0x800030E6 = (u16)(*(u16*)(lbl_805381e0 + 2) | 0x8000);
            break;
        default:
            *(volatile u16*)0x800030E6 = 1;
            break;
    }
}

void ReportOSInfo_8026E59C(void) {
    u32 consoleType;
    OSIOSRev rev;
    u32 mem1;
    u32 mem2;
    void* lo;
    void* hi;

    OSReport("\nRevolution OS\n");
    OSReport("Kernel built : %s %s\n", "Apr 24 2007", "11:50:47");
    OSReport("Console Type : ");
    consoleType = OSGetConsoleType();
    switch (consoleType & 0xF0000000) {
        case 0:
            switch (consoleType) {
                case 0x11:
                    OSReport("Pre-production board 1\n");
                    break;
                case 0x12:
                    OSReport("Pre-production board 2-1\n");
                    break;
                case 0x20:
                    OSReport("Pre-production board 2-2\n");
                    break;
                default:
                    OSReport("Retail %d\n", consoleType);
                    break;
            }
            break;
        case 0x10000000:
            switch (consoleType) {
                case 0x10000021:
                    OSReport("NDEV 2.1\n");
                    break;
                case 0x10000020:
                    OSReport("NDEV 2.0\n");
                    break;
                case 0x10000012:
                    OSReport("NDEV 1.2\n");
                    break;
                case 0x10000011:
                    OSReport("NDEV 1.1\n");
                    break;
                case 0x10000010:
                    OSReport("NDEV 1.0\n");
                    break;
                case 0x10000008:
                    OSReport("Revolution Emulator\n");
                    break;
                default:
                    OSReport("Emulation platform (%08x)\n", consoleType);
                    break;
            }
            break;
        case 0x20000000:
            OSReport("TDEV-based emulation HW%d\n", (consoleType & 0x0FFFFFFF) - 3);
            break;
        default:
            OSReport("%08x\n", consoleType);
            break;
    }

    __OSGetIOSRev(&rev);
    OSReport("Firmware     : %d.%d.%d ", rev.major, rev.minor, rev.micro);
    OSReport("(%d/%d/%d)\n", rev.month, rev.date, rev.year);

    OSReport("Memory %d MB\n", (OSGetConsoleSimulatedMem1Size() + OSGetConsoleSimulatedMem2Size()) >> 20);

    hi = OSGetMEM1ArenaHi();
    lo = OSGetMEM1ArenaLo();
    OSReport("MEM1 Arena : 0x%x - 0x%x\n", lo, hi);

    hi = OSGetMEM2ArenaHi();
    lo = OSGetMEM2ArenaLo();
    OSReport("MEM2 Arena : 0x%x - 0x%x\n", lo, hi);
}

void OSInit(void) {
    void* bi2;
    void* arenaLo;
    void* arenaHi;

    if (AreWeInitialized_805AEAD4) {
        return;
    }
    AreWeInitialized_805AEAD4 = 1;

    __OSStartTime = __OSGetSystemTime();
    OSDisableInterrupts();
    __OSGetExecParams(&__OSRebootParams);

    PPCMtmmcr0(0);
    PPCMtmmcr1(0);
    PPCMtpmc1(0);
    PPCMtpmc2(0);
    PPCMtpmc3(0);
    PPCMtpmc4(0);
    PPCMthid4(0x83900000);
    PPCDisableSpeculation();
    PPCSetFpNonIEEEMode();

    BootInfo_805AEB00 = (OSBootInfo*)0x80000000;
    BI2DebugFlag_805AEAFC = NULL;
    __DVDLongFileNameFlag = 0;

    bi2 = *(void**)0x800000F4;
    if (bi2 != NULL) {
        BI2DebugFlag_805AEAFC = (u32*)((u8*)bi2 + 0xc);
        __PADSpec = *(u32*)((u8*)bi2 + 0x24);
        *(u8*)0x800030E8 = (u8)(*BI2DebugFlag_805AEAFC);
        *(u8*)0x800030E9 = (u8)__PADSpec;
    } else if (BootInfo_805AEB00->arenaHi != NULL) {
        BI2DebugFlagHolder_805AEAF8 = *(u8*)0x800030E8;
        BI2DebugFlag_805AEAFC = &BI2DebugFlagHolder_805AEAF8;
        __PADSpec = *(u8*)0x800030E9;
    }

    __DVDLongFileNameFlag = 1;

    arenaLo = *(void**)0x8000310C;
    if (arenaLo == NULL) {
        if (((u32)__ArenaLo & 0x30000000) == 0) {
            arenaLo = BootInfo_805AEB00->arenaLo ? BootInfo_805AEB00->arenaLo : (void*)__ArenaLo;
            if (BootInfo_805AEB00->arenaLo == NULL && BI2DebugFlag_805AEAFC != NULL && *BI2DebugFlag_805AEAFC < 2) {
                arenaLo = (void*)(((u32)_stack_addr + 0x1f) & ~0x1f);
            }
        } else {
            arenaLo = (void*)0x80004000;
        }
    }
    OSSetMEM1ArenaLo(arenaLo);

    arenaHi = *(void**)0x80003110;
    if (arenaHi == NULL) {
        arenaHi = BootInfo_805AEB00->arenaHi ? BootInfo_805AEB00->arenaHi : (void*)__ArenaHi;
    }
    OSSetMEM1ArenaHi(arenaHi);

    arenaLo = *(void**)0x80003124;
    if (arenaLo != NULL) {
        if (((u32)__ArenaLo & 0x30000000) == 0x10000000) {
            arenaLo = __ArenaLo;
            if (BI2DebugFlag_805AEAFC != NULL && *BI2DebugFlag_805AEAFC < 2) {
                arenaLo = (void*)(((u32)_stack_addr + 0x1f) & ~0x1f);
            }
        } else if ((u32)arenaLo >= 0x90000000 && (u32)arenaLo < 0x90000800) {
            arenaLo = (void*)0x90000800;
        }
        OSSetMEM2ArenaLo(arenaLo);
    }

    arenaHi = *(void**)0x80003128;
    if (arenaHi != NULL) {
        OSSetMEM2ArenaHi(arenaHi);
    }

    __OSInitIPCBuffer();
    OSExceptionInit();
    __OSInitSystemCall();
    __OSInitAlarm();
    __OSModuleInit();
    __OSInterruptInit();
    __OSContextInit();
    __OSCacheInit();
    EXIInit();
    SIInit();
    __OSInitSram();
    __OSThreadInit();
    __OSInitAudioSystem();
    PPCMthid2(PPCMfhid2() & ~0x40000000);

    if (!__OSInIPL) {
        __OSInitMemoryProtection();
    }

    ReportOSInfo_8026E59C();
    OSRegisterVersion(__OSVersion);

    if (BI2DebugFlag_805AEAFC != NULL && *BI2DebugFlag_805AEAFC >= 2) {
        EnableMetroTRKInterrupts();
    }

    ClearArena();
    ClearMEM2Arena();
    OSEnableInterrupts();
    IPCCltInit();

    if (!__OSInNandBoot && !__OSInReboot) {
        __OSInitSTM();
        SCInit();
        while (SCCheckStatus() == 1) {
        }
        __OSInitNet();
    }

    if (!__OSInIPL) {
        switch (*(u8*)0x8000315C) {
            case 0x81:
                OSReport("OS ERROR: boot program is not for RVL target. Please use correct boot program.\n");
                OSPanic("OS.c", 0x458, "Failed to run app");
                break;
        }
        switch (*(u8*)0x8000315D) {
            case 0x81:
                OSReport("OS ERROR: apploader[D].img is not for RVL target. Please use correct apploader[D].img.\n");
                OSPanic("OS.c", 0x46a, "Failed to run app");
                break;
        }

        DVDInit();
        if (__OSIsGcam) {
            *(volatile u16*)0x800030E6 = 0x9000;
        } else if (*(volatile u16*)0x800030E6 == 0) {
            DCInvalidateRange(lbl_805381e0, 0x20);
            DVDInquiryAsync(lbl_80538200, lbl_805381e0, InquiryCallback);
        }
    }

    if (!__OSInIPL && !__OSInNandBoot && !__OSInReboot) {
        __OSStartPlayRecord();
    }
}

static const u32 __OSExceptionLocations[15] = {
    0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800,
    0x900, 0xc00, 0xd00, 0xf00, 0x1300, 0x1400, 0x1700
};

static void OSExceptionInit(void) {
    u8 exception;
    void* destAddr;
    u32* opCodeAddr;
    u32 oldOpCode;
    u32 handlerSize;
    u32 dbJumpSize;
    u32* p;
    u32 i;

    opCodeAddr = (u32*)__OSEVSetNumber;
    oldOpCode = *opCodeAddr;
    handlerSize = (u32)((u8*)__OSEVEnd - (u8*)__OSEVStart);

    if (*(u32*)0x80000060 == 0) {
        u32 intSize;
        DBPrintf("Installing OSDBIntegrator\n");
        intSize = (u32)((u8*)__OSDBINTEND - (u8*)__OSDBINTSTART);
        memcpy((void*)0x80000060, __OSDBINTSTART, intSize);
        DCFlushRangeNoSync((void*)0x80000060, intSize);
        asm { sync }
        ICInvalidateRange((void*)0x80000060, intSize);
    }

    dbJumpSize = (u32)((u8*)__OSDBJUMPEND - (u8*)__OSDBINTEND);
    for (exception = 0; exception < 15; exception++) {
        if (BI2DebugFlag_805AEAFC != NULL && *BI2DebugFlag_805AEAFC >= 2 && __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }

        *opCodeAddr = oldOpCode | exception;

        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy(__DBVECTOR, __OSDBINTEND, dbJumpSize);
        } else {
            p = (u32*)__DBVECTOR;
            for (i = 0; i < dbJumpSize; i += 4) {
                *p++ = 0x60000000;
            }
        }

        destAddr = (void*)(__OSExceptionLocations[exception] + 0x80000000);
        memcpy(destAddr, __OSEVStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        asm { sync }
        ICInvalidateRange(destAddr, handlerSize);
    }

    OSExceptionTable_805AEAD8 = (OSExceptionHandler*)0x80003000;
    for (exception = 0; exception < 15; exception++) {
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    }

    *opCodeAddr = oldOpCode;
    DBPrintf("Exceptions initialized...\n");
}

static asm void __OSDBIntegrator(void) {
    nofralloc
entry __OSDBINTSTART
    li r5, 0x40
    mflr r3
    stw r3, 0xc(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtlr r3
    li r3, 0x30
    mtmsr r3
    blr
entry __OSDBINTEND
}

asm void func_8026eed4(void) {
    nofralloc
    bl __OSDBINTEND
entry __OSDBJUMPEND
}

OSExceptionHandler __OSSetExceptionHandler(u8 exception, OSExceptionHandler handler) {
    OSExceptionHandler oldHandler = OSExceptionTable_805AEAD8[exception];
    OSExceptionTable_805AEAD8[exception] = handler;
    return oldHandler;
}

OSExceptionHandler __OSGetExceptionHandler(u8 exception) {
    return OSExceptionTable_805AEAD8[exception];
}

static asm void OSExceptionVector(void) {
    nofralloc
entry __OSEVStart
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 0x2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
entry __DBVECTOR
    nop
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
entry __OSEVSetNumber
    li r3, 0x0
    lwz r4, 0xd4(r0)
    rlwinm. r5, r5, 0, 30, 30
    bne _recoverable
    lis r5, OSDefaultExceptionHandler@ha
    addi r5, r5, OSDefaultExceptionHandler@l
    mtsrr0 r5
    rfi
_recoverable:
    rlwinm r5, r3, 2, 22, 29
    lwz r5, 0x3000(r5)
    mtsrr0 r5
    rfi
entry __OSEVEnd
    nop
}

asm void OSDefaultExceptionHandler(register u8 exception, register void* context) {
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
    mfdsisr r5
    mfdar r6
    stwu r1, -0x8(r1)
    b __OSUnhandledException
}

void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    asm {
        sync
        li r3, 0
        mtspr GQR0, r3
        mtspr GQR1, r3
        mtspr GQR2, r3
        mtspr GQR3, r3
        mtspr GQR4, r3
        mtspr GQR5, r3
        mtspr GQR6, r3
        mtspr GQR7, r3
    }
}

u32 __OSGetDIConfig(void) {
    return (*(volatile u32*)0xCD006024) & 0xff;
}

void OSRegisterVersion(const char* id) {
    OSReport("%s\n", id);
}

const char* OSGetAppGamename(void) {
    const char* name = (const char*)0x80003180;
    if (__OSInIPL) {
        name = lbl_805ae240;
    }
    lbl_805aeaf0[0] = name[0];
    lbl_805aeaf0[1] = name[1];
    lbl_805aeaf0[2] = name[2];
    lbl_805aeaf0[3] = name[3];
    lbl_805aeaf0[4] = '\0';
    return lbl_805aeaf0;
}

u8 OSGetAppType(void) {
    if (__OSInIPL) {
        return 0x40;
    }
    return *(u8*)0x80003184;
}
