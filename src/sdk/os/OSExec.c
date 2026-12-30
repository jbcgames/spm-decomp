#include <common.h>
#include <msl/stdio.h>
#include <msl/string.h>

typedef struct OSExecParams {
    s32 valid;
    u32 restartCode;
    u32 bootDol;
    void* regionStart;
    void* regionEnd;
    s32 argsUseDefault;
    void* argsAddr;
} OSExecParams;

typedef struct IOSIoVector {
    void* base;
    u32 length;
} IOSIoVector;

typedef struct ApploaderHeader {
    char date[16];
    void (*entry)(void (**init)(void (*)(const char*, ...)),
                  s32 (**main)(void**, s32*, s32*),
                  void* (**close)(void));
    u32 size;
    u32 trailerSize;
    u32 pad;
} ApploaderHeader;

typedef struct DVDCommandBlock {
    u8 pad[0x30];
} DVDCommandBlock;

typedef struct GameToc {
    u32 numPartitions;
    u32 partitionInfoOffset;
} GameToc;

typedef struct PartitionInfo {
    u32 offset;
    u32 type;
} PartitionInfo;

extern void OSReport(const char* fmt, ...);
extern s32 OSDisableInterrupts(void);
extern s32 OSEnableInterrupts(void);
extern void* OSAllocFromMEM1ArenaLo(u32 size, u32 align);
extern void OSSetArenaLo(void* addr);
extern void OSGetSaveRegion(void** start, void** end);
extern void ICFlashInvalidate(void);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void __OSReturnToMenuForError(void);
extern void __OSHotReset(void);
extern void DVDInit(void);
extern s32 DVDSetAutoInvalidation(s32 autoInval);
extern void DVDResume(void);
extern void __DVDPrepareResetAsync(void (*cb)(s32));
extern s32 DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, void* cb, s32 prio);
extern s32 DVDGetCommandBlockStatus(const DVDCommandBlock* block);
extern void DVDLowInit(void);
extern s32 DVDLowClosePartition(void (*cb)(s32));
extern s32 DVDLowUnencryptedRead(void* destAddr, u32 length, u32 wordOffset, void (*cb)(s32));
extern s32 DVDLowOpenPartition(u32 partitionWordOffset, void* eticket, u32 numTmdBytes, void* tmd, void* tmdBuf, void (*cb)(s32));
extern s32 DVDLowReadDiskId(void* diskId, void (*cb)(s32));
extern s32 IOS_Open(const char* path, u32 mode);
extern s32 IOS_Close(s32 fd);
extern s32 IOS_Ioctlv(s32 fd, s32 cmd, u32 readCount, u32 writeCount, IOSIoVector* vect);
extern s32 IOS_IoctlvReboot(s32 fd, s32 cmd, u32 readCount, u32 writeCount, IOSIoVector* vect);

extern u32 __DVDLayoutFormat;
extern u8 lbl_80538280[];

static volatile s32 lbl_805aeb44;
static GameToc* lbl_805aeb40;
static PartitionInfo* lbl_805aeb3c;
static PartitionInfo* lbl_805aeb38;
static u8* lbl_805aeb34;
static volatile s32 lbl_805aeb2c;
static s32 lbl_805aeb28;

s32 PackArgs(void* addr, s32 argc, char* argv[]);
void Run(register void* entryPoint);
void func_80271424(s32 result);
void __OSGetExecParams(OSExecParams* params);
void func_80271454(s32 result);
void __OSLaunchNextFirmware(void);
void __OSLaunchMenu(void);
void __OSRelaunchTitle(void);
void __OSBootDolSimple(u32 doloffset, u32 restartCode, void* regionStart, void* regionEnd,
                       s32 argsUseDefault, s32 argc, char* argv[]);
void __OSBootDol(u32 doloffset, u32 restartCode, char* argv[]);
s32 _ES_GetTicketViews(s32* fd, u64 titleId, void* views, u32* numViews);
s32 _ES_LaunchTitle(s32* fd, u64 titleId, void* views);

#define OS_EXEC_PARAMS (*(OSExecParams**)0x800030F0)
#define OS_BOOT_INFO_OFFSET (*(u32*)0x800030F4)
#define OS_BI2_FLAG (*(u8*)0x800030E2)
#define OS_SAVED_REGION_START (*(void**)0x812FDFF0)
#define OS_SAVED_REGION_END (*(void**)0x812FDFEC)

s32 PackArgs(void* addr, s32 argc, char* argv[]) {
    s32 numArgs;
    char* bootInfo2;
    char* ptr;
    char** list;
    u32 i;

    bootInfo2 = (char*)addr;
    memset(bootInfo2, 0, 0x2000);

    if (argc == 0) {
        *(u32*)(bootInfo2 + 8) = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + 0x2000;
        while (--argc >= 0) {
            ptr -= (strlen(argv[argc]) + 1);
            strcpy(ptr, argv[argc]);
            argv[argc] = (char*)(ptr - bootInfo2);
        }

        ptr = bootInfo2 + ((ptr - bootInfo2) & ~3);
        ptr -= ((numArgs + 1) * 4);
        list = (char**)ptr;

        for (i = 0; i < (u32)(numArgs + 1); i++) {
            list[i] = argv[i];
        }

        ptr -= 4;
        *(s32*)ptr = numArgs;
        *(u32*)(bootInfo2 + 8) = (u32)(ptr - bootInfo2);
    }

    return 1;
}

asm void Run(register void* entryPoint) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, entryPoint
    bl ICFlashInvalidate
    sync
    isync
    mtctr r31
    bctr
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

void func_80271424(s32 result) {
    (void)result;
    lbl_805aeb44 = 1;
}

void __OSGetExecParams(OSExecParams* params) {
    if (OS_EXEC_PARAMS >= (OSExecParams*)0x80000000) {
        memcpy(params, OS_EXEC_PARAMS, sizeof(OSExecParams));
    } else {
        params->valid = 0;
    }
}

void func_80271454(s32 result) {
    lbl_805aeb2c = result;
}

static inline void WaitDVDLow(void) {
    while (lbl_805aeb2c == 0) {
    }
    if ((u32)lbl_805aeb2c != 1) {
        OSReport("\nsecurity error(%d) has occurred", lbl_805aeb2c);
        __OSReturnToMenuForError();
    }
}

static inline s32 ES_Init(s32* fd) {
    s32 ret = 0;
    *fd = IOS_Open("/dev/es", 0);
    if (*fd < 0) {
        ret = *fd;
    }
    return ret;
}

void __OSLaunchNextFirmware(void) {
    volatile u8 dummy[4] = { 0xff, 0xff, 0xff, 0x00 };
    s32 fd = -1;
    u32 numViews = 1;
    u8* base = lbl_80538280;
    u8* buf = base + 0x10000;
    u8 i;
    s32 err;
    u64 titleId;

    (void)dummy;

    lbl_805aeb2c = 0;
    DVDLowClosePartition(func_80271454);
    WaitDVDLow();

    lbl_805aeb40 = (GameToc*)(buf - 0x4300);
    lbl_805aeb2c = 0;
    DVDLowUnencryptedRead(lbl_805aeb40, 0x20, 0x10000, func_80271454);
    WaitDVDLow();

    lbl_805aeb3c = (PartitionInfo*)(buf - 0x42e0);
    lbl_805aeb2c = 0;
    DVDLowUnencryptedRead(lbl_805aeb3c, 0x20, lbl_805aeb40->partitionInfoOffset, func_80271454);
    WaitDVDLow();

    lbl_805aeb38 = NULL;
    for (i = 0; i < lbl_805aeb40->numPartitions; i++) {
        if (lbl_805aeb3c->type == 0) {
            lbl_805aeb38 = lbl_805aeb3c;
        }
        lbl_805aeb3c++;
    }

    lbl_805aeb2c = 0;
    DVDLowOpenPartition(lbl_805aeb38->offset, NULL, 0, NULL, buf - 0x42c0, func_80271454);
    WaitDVDLow();

    lbl_805aeb2c = 0;
    DVDLowClosePartition(func_80271454);
    WaitDVDLow();

    lbl_805aeb34 = buf - 0x42c0;
    titleId = *(u64*)(lbl_805aeb34 + 0x184);

    err = ES_Init(&fd);
    if (err != 0) {
        OSReport("\nsecurity error(%d) has occurred", err);
        __OSHotReset();
    }

    err = _ES_GetTicketViews(&fd, titleId, NULL, &numViews);
    if (numViews != 1 || err != 0) {
        OSReport("\nsecurity error(%d) has occurred", err);
        __OSHotReset();
    }

    err = _ES_GetTicketViews(&fd, titleId, base, &numViews);
    if (err != 0) {
        OSReport("\nsecurity error(%d) has occurred", err);
        __OSHotReset();
    }

    err = _ES_LaunchTitle(&fd, titleId, base);
    if (err != 0) {
        OSReport("\nsecurity error(%d) has occurred", err);
        __OSHotReset();
    }

    if (fd >= 0) {
        if (IOS_Close(fd) == 0) {
            fd = -1;
        }
    }

    DVDLowInit();
    lbl_805aeb2c = 0;
    DVDLowReadDiskId(buf + 0x740, func_80271454);
    WaitDVDLow();

    lbl_805aeb40 = (GameToc*)(buf - 0x4300);
    lbl_805aeb2c = 0;
    DVDLowUnencryptedRead(lbl_805aeb40, 0x20, 0x10000, func_80271454);
    WaitDVDLow();

    lbl_805aeb3c = (PartitionInfo*)(buf - 0x42e0);
    lbl_805aeb2c = 0;
    DVDLowUnencryptedRead(lbl_805aeb3c, 0x20, lbl_805aeb40->partitionInfoOffset, func_80271454);
    WaitDVDLow();

    lbl_805aeb38 = NULL;
    for (i = 0; i < lbl_805aeb40->numPartitions; i++) {
        if (lbl_805aeb3c->type == 0) {
            lbl_805aeb38 = lbl_805aeb3c;
        }
        lbl_805aeb3c++;
    }

    lbl_805aeb2c = 0;
    DVDLowOpenPartition(lbl_805aeb38->offset, NULL, 0, NULL, buf - 0x42c0, func_80271454);
    WaitDVDLow();
}

void __OSLaunchMenu(void) {
    volatile u8 dummy[4] = { 0xff, 0xff, 0xff, 0x00 };
    s32 fd = -1;
    u32 numViews = 1;
    u8* base = lbl_80538280;
    s32 err;

    (void)dummy;

    err = ES_Init(&fd);
    if (err != 0) {
        return;
    }

    err = _ES_GetTicketViews(&fd, 0x0000000100000002ULL, NULL, &numViews);
    if (numViews != 1 || err != 0) {
        return;
    }

    err = _ES_GetTicketViews(&fd, 0x0000000100000002ULL, base, &numViews);
    if (err != 0) {
        return;
    }

    err = _ES_LaunchTitle(&fd, 0x0000000100000002ULL, base);
    if (err != 0) {
        return;
    }

    while (1) {
    }
}

static inline s32 ES_GetTitleId(s32* fd, u64* titleId) {
    IOSIoVector vec[1] __attribute__((aligned(32)));
    u64 id __attribute__((aligned(32)));
    s32 ret;

    if (*fd < 0 || titleId == NULL) {
        return -1017;
    }

    vec[0].base = &id;
    vec[0].length = sizeof(u64);
    ret = IOS_Ioctlv(*fd, 0x20, 0, 1, vec);
    if (ret == 0) {
        *titleId = id;
    }
    return ret;
}

void __OSRelaunchTitle(void) {
    s32 fd = -1;
    u32 numViews = 1;
    u64 titleId __attribute__((aligned(32)));
    void* views;
    s32 err;

    err = ES_Init(&fd);
    if (err != 0) {
        return;
    }

    err = ES_GetTitleId(&fd, &titleId);
    if (err != 0) {
        return;
    }

    err = _ES_GetTicketViews(&fd, titleId, NULL, &numViews);
    if (err != 0) {
        return;
    }

    views = OSAllocFromMEM1ArenaLo(numViews * 0xd8, 32);
    err = _ES_GetTicketViews(&fd, titleId, views, &numViews);
    if (err != 0) {
        return;
    }

    err = _ES_LaunchTitle(&fd, titleId, views);
    if (err != 0) {
        return;
    }

    while (1) {
    }
}

static inline void ReadDisc(void* addr, s32 length, s32 offset) {
    DVDCommandBlock block;
    DVDReadAbsAsyncPrio(&block, addr, length, offset, NULL, 0);
    while (DVDGetCommandBlockStatus(&block) != 0) {
        if (DVDGetCommandBlockStatus(&block) > 2 || DVDGetCommandBlockStatus(&block) < 0) {
            __OSReturnToMenuForError();
        }
    }
}

static inline s32 GetApploaderPosition(void) {
    u32* tgcHeader;
    if (lbl_805aeb28 != 0) {
        return lbl_805aeb28;
    }
    if (OS_BOOT_INFO_OFFSET != 0) {
        tgcHeader = (u32*)OSAllocFromMEM1ArenaLo(0x40, 0x20);
        ReadDisc(tgcHeader, 0x40, (s32)OS_BOOT_INFO_OFFSET >> 2);
        lbl_805aeb28 = (s32)(OS_BOOT_INFO_OFFSET + tgcHeader[14]) >> 2;
    } else {
        lbl_805aeb28 = 0x910;
    }
    return lbl_805aeb28;
}

void __OSBootDolSimple(u32 doloffset, u32 restartCode, void* regionStart, void* regionEnd,
                       s32 argsUseDefault, s32 argc, char* argv[]) {
    OSExecParams* work;
    OSExecParams* params;
    ApploaderHeader* header;
    void (*appInit)(void (*)(const char*, ...));
    s32 (*appMain)(void**, s32*, s32*);
    void* (*appClose)(void);
    void* addr;
    s32 length;
    s32 offset;
    void* entryPoint;

    OSDisableInterrupts();

    work = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    work->valid = 1;
    work->restartCode = restartCode;
    work->regionStart = regionStart;
    work->regionEnd = regionEnd;
    work->argsUseDefault = argsUseDefault;

    if (!argsUseDefault) {
        work->argsAddr = OSAllocFromMEM1ArenaLo(0x2000, 1);
        PackArgs(work->argsAddr, argc, argv);
    }

    DVDInit();
    DVDSetAutoInvalidation(1);
    DVDResume();

    lbl_805aeb44 = 0;
    __DVDPrepareResetAsync(func_80271424);
    __OSMaskInterrupts(0xFFFFFFF0);
    __OSUnmaskInterrupts(0x10);
    OSEnableInterrupts();

    while (lbl_805aeb44 != 1) {
    }

    __OSLaunchNextFirmware();

    header = (ApploaderHeader*)OSAllocFromMEM1ArenaLo(0x20, 0x20);
    ReadDisc(header, 0x20, GetApploaderPosition());
    ReadDisc((void*)0x81200000, (s32)((header->size + 0x1f) & ~0x1f), GetApploaderPosition() + 8);
    ICInvalidateRange((void*)0x81200000, (header->size + 0x1f) & ~0x1f);

    if (strncmp(header->date, "2004/02/01", 10) > 0) {
        if (doloffset == 0xFFFFFFFF) {
            doloffset = ((header->size + 0x20) >> 2) + GetApploaderPosition();
        }
        work->bootDol = doloffset;

        header->entry(&appInit, &appMain, &appClose);

        params = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
        memcpy(params, work, sizeof(OSExecParams));
        OS_EXEC_PARAMS = params;

        appInit(OSReport);
        OSSetArenaLo(params);

        while (appMain(&addr, &length, &offset)) {
            ReadDisc(addr, length, (s32)((u32)offset >> __DVDLayoutFormat));
        }

        entryPoint = appClose();

        params = (OSExecParams*)OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
        memcpy(params, work, sizeof(OSExecParams));
        OS_EXEC_PARAMS = params;

        *(volatile u32*)0xCC003024 = 7;
        OSDisableInterrupts();
        Run(entryPoint);
    } else {
        OS_SAVED_REGION_START = regionStart;
        OS_SAVED_REGION_END = regionEnd;
        OS_BI2_FLAG = 1;

        ReadDisc((void*)0x81330000, (s32)((header->trailerSize + 0x1f) & ~0x1f),
                 (s32)(((header->size + 0x20) >> 2) + GetApploaderPosition()));
        ICInvalidateRange((void*)0x81330000, (header->trailerSize + 0x1f) & ~0x1f);
        OSDisableInterrupts();
        ICFlashInvalidate();
        Run((void*)0x81330000);
    }
}

void __OSBootDol(u32 doloffset, u32 restartCode, char* argv[]) {
    char doloffInString[20];
    s32 argvlen;
    char** argvToPass;
    s32 i;
    void* saveStart;
    void* saveEnd;

    OSGetSaveRegion(&saveStart, &saveEnd);
    sprintf(doloffInString, "%d", doloffset);

    argvlen = 0;
    if (argv != NULL) {
        while (argv[argvlen] != NULL) {
            argvlen++;
        }
    }
    argvlen++;

    argvToPass = (char**)OSAllocFromMEM1ArenaLo((u32)(argvlen + 1) * 4, 1);
    argvToPass[0] = doloffInString;
    for (i = 1; i < argvlen; i++) {
        argvToPass[i] = argv[i - 1];
    }

    __OSBootDolSimple(0xFFFFFFFF, restartCode, saveStart, saveEnd, 0, argvlen, argvToPass);
}

#pragma dont_inline on
s32 _ES_GetTicketViews(s32* fd, u64 titleId, void* views, u32* numViews) {
    IOSIoVector vec[3] __attribute__((aligned(32)));
    u64 id __attribute__((aligned(32)));
    u32 cnt __attribute__((aligned(32)));
    u8 _pad[0xc0] __attribute__((aligned(32)));
    s32 ret;
    (void)_pad;

    if (*fd < 0 || numViews == NULL) {
        return -1017;
    }

    if (((u32)views & 0x1f) != 0) {
        return -1017;
    }

    id = titleId;

    if (views == NULL) {
        vec[0].base = &id;
        vec[0].length = sizeof(u64);
        vec[1].base = &cnt;
        vec[1].length = sizeof(u32);
        ret = IOS_Ioctlv(*fd, 0x12, 1, 1, vec);
        if (ret == 0) {
            *numViews = cnt;
        }
        return ret;
    } else {
        if (*numViews == 0) {
            return -1017;
        }
        cnt = *numViews;
        vec[0].base = &id;
        vec[0].length = sizeof(u64);
        vec[1].base = &cnt;
        vec[1].length = sizeof(u32);
        vec[2].base = views;
        vec[2].length = *numViews * 0xd8;
        return IOS_Ioctlv(*fd, 0x13, 2, 1, vec);
    }
}

s32 _ES_LaunchTitle(s32* fd, u64 titleId, void* views) {
    IOSIoVector vec[2] __attribute__((aligned(32)));
    u64 id __attribute__((aligned(32)));
    u8 _pad[0xc0] __attribute__((aligned(32)));
    (void)_pad;

    if (*fd < 0) {
        return -1017;
    }

    if (((u32)views & 0x1f) != 0) {
        return -1017;
    }

    id = titleId;
    vec[0].base = &id;
    vec[0].length = sizeof(u64);
    vec[1].base = views;
    vec[1].length = 0xd8;
    return IOS_IoctlvReboot(*fd, 8, 2, 0, vec);
}
#pragma dont_inline reset
