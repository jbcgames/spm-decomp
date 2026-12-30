#include <common.h>
typedef struct {
    u8 pad[0x10];
    const u8 *lower_map_ptr;
} __ctype_cmpt;

typedef struct {
    u8 pad[0x38];
    __ctype_cmpt *ctype_cmpt_ptr;
} __locale;

extern __locale _current_locale;

static inline int my_tolower(int c) {
    return (c < 0 || c >= 0x100) ? c : (int)_current_locale.ctype_cmpt_ptr->lower_map_ptr[c];
}
#define tolower my_tolower


typedef struct FSTEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} FSTEntry;

typedef struct DVDCommandBlock {
    struct DVDCommandBlock *next;
    struct DVDCommandBlock *prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *addr;
    u32 currTransferSize;
    u32 transferredSize;
    void *id;
    void (*callback)(s32 result, struct DVDCommandBlock *block);
    void *userData;
} DVDCommandBlock;

typedef struct DVDFileInfo {
    DVDCommandBlock cb;
    u32 startAddr;
    u32 length;
    void (*callback)(s32 result, struct DVDFileInfo *fileInfo);
} DVDFileInfo;

typedef struct OSBootInfo {
    u8 pad[0x38];
    void *FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

extern void OSPanic(const char *file, s32 line, const char *msg, ...);
extern s32 DVDCancel(DVDCommandBlock *block);
extern s32 DVDReadAbsAsyncPrio(DVDCommandBlock *block, void *addr, s32 length, u32 offset, void (*callback)(s32, DVDCommandBlock *), s32 prio);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSSleepThread(OSThreadQueue *queue);
extern void OSWakeupThread(OSThreadQueue *queue);

extern u32 __DVDLayoutFormat;
extern OSThreadQueue __DVDThreadQueue;

static OSBootInfo *BootInfo;
static FSTEntry *FstStart;
static char *FstStringStart;
static u32 MaxEntryNum;
static u32 currentDirectory;
u32 __DVDLongFileNameFlag = 1;

void __DVDFSInit(void);
s32 DVDConvertPathToEntrynum(const char *pathPtr);
s32 DVDFastOpen(s32 entrynum, DVDFileInfo *fileInfo);
s32 DVDClose(DVDFileInfo *fileInfo);
s32 DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, void (*callback)(s32, DVDFileInfo *), s32 prio);
void cbForReadAsync(s32 result, DVDCommandBlock *block);
s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio);
void cbForReadSync(s32 result, DVDCommandBlock *block);

void __DVDFSInit(void) {
    BootInfo = (OSBootInfo *)0x80000000;
    FstStart = (FSTEntry *)BootInfo->FSTLocation;
    if (FstStart != NULL) {
        MaxEntryNum = FstStart[0].nextEntryOrLength;
        FstStringStart = (char *)&FstStart[MaxEntryNum];
    }
}

static s32 isSame(const char *path, const char *string) {
    while (*string != '\0') {
        if (tolower(*path++) != tolower(*string++)) {
            return 0;
        }
    }
    if (*path == '/' || *path == '\0') {
        return 1;
    }
    return 0;
}

s32 DVDConvertPathToEntrynum(const char *pathPtr) {
    const char *ptr;
    char *stringPtr;
    s32 isDir;
    u32 length;
    u32 dirLookAt;
    u32 i;
    const char *origPathPtr = pathPtr;
    const char *extentionStart;
    s32 illegal;
    s32 extention;

    dirLookAt = currentDirectory;

    while (1) {
        if (*pathPtr == '\0') {
            return (s32)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = FstStart[dirLookAt].parentOrPosition;
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)FstStart[dirLookAt].parentOrPosition;
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        if (__DVDLongFileNameFlag == 0) {
            extention = 0;
            illegal = 0;

            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
                if (*ptr == '.') {
                    if ((ptr - pathPtr > 8) || (extention == 1)) {
                        illegal = 1;
                        break;
                    }
                    extention = 1;
                    extentionStart = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = 1;
                }
            }

            if ((extention == 1) && (ptr - extentionStart > 3)) {
                illegal = 1;
            }

            if (illegal) {
                OSPanic("dvdfs.c", 443, "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): specified directory or file (%s) doesn't match standard 8.3 format. This is a temporary restriction and will be removed soon\n", origPathPtr);
            }
        } else {
            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {}
        }

        isDir = (*ptr == '\0') ? 0 : 1;
        length = (u32)(ptr - pathPtr);

        ptr = pathPtr;

        for (i = dirLookAt + 1; i < FstStart[dirLookAt].nextEntryOrLength;
             i = ((FstStart[i].isDirAndStringOff & 0xFF000000) != 0) ? FstStart[i].nextEntryOrLength : (i + 1)) {
            if (((FstStart[i].isDirAndStringOff & 0xFF000000) == 0) && (isDir == 1)) {
                continue;
            }
            stringPtr = FstStringStart + (FstStart[i].isDirAndStringOff & 0x00FFFFFF);
            if (isSame(ptr, stringPtr) == 1) {
                goto hier;
            }
        }

        return -1;

    hier:
        if (!isDir) {
            return (s32)i;
        }
        dirLookAt = i;
        pathPtr += length + 1;
    }
}

s32 DVDFastOpen(s32 entrynum, DVDFileInfo *fileInfo) {
    if ((entrynum < 0) || ((u32)entrynum >= MaxEntryNum) ||
        ((FstStart[entrynum].isDirAndStringOff & 0xFF000000) != 0)) {
        return 0;
    }

    fileInfo->startAddr = FstStart[entrynum].parentOrPosition >> __DVDLayoutFormat;
    fileInfo->length = FstStart[entrynum].nextEntryOrLength;
    fileInfo->callback = NULL;
    fileInfo->cb.state = 0;

    return 1;
}

s32 DVDClose(DVDFileInfo *fileInfo) {
    DVDCancel(&fileInfo->cb);
    return 1;
}

s32 DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, void (*callback)(s32, DVDFileInfo *), s32 prio) {
    if (!(0 <= offset && (u32)offset <= fileInfo->length)) {
        OSPanic("dvdfs.c", 823, "DVDReadAsync(): specified area is out of the file  ");
    }

    if (!(0 <= offset + length && (u32)(offset + length) < fileInfo->length + 32)) {
        OSPanic("dvdfs.c", 829, "DVDReadAsync(): specified area is out of the file  ");
    }

    fileInfo->callback = callback;
    DVDReadAbsAsyncPrio(&fileInfo->cb, addr, length, fileInfo->startAddr + (u32)(offset >> 2), cbForReadAsync, prio);
    return 1;
}

void cbForReadAsync(s32 result, DVDCommandBlock *block) {
    DVDFileInfo *fileInfo = (DVDFileInfo *)block;
    if (fileInfo->callback != NULL) {
        fileInfo->callback(result, fileInfo);
    }
}

s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio) {
    s32 result;
    DVDCommandBlock *block;
    s32 state;
    s32 enabled;
    s32 retVal;

    if (!(0 <= offset && (u32)offset <= fileInfo->length)) {
        OSPanic("dvdfs.c", 893, "DVDRead(): specified area is out of the file  ");
    }

    if (!(0 <= offset + length && (u32)(offset + length) < fileInfo->length + 32)) {
        OSPanic("dvdfs.c", 899, "DVDRead(): specified area is out of the file  ");
    }

    block = &fileInfo->cb;
    result = DVDReadAbsAsyncPrio(block, addr, length, fileInfo->startAddr + (u32)(offset >> 2), cbForReadSync, prio);
    if (result == 0) {
        return -1;
    }

    enabled = OSDisableInterrupts();
    while (1) {
        state = block->state;
        if (state == 0) {
            retVal = (s32)block->transferredSize;
            break;
        }
        if (state == -1) {
            retVal = -1;
            break;
        }
        if (state == 10) {
            retVal = -3;
            break;
        }
        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

void cbForReadSync(s32 result, DVDCommandBlock *block) {
    (void)result;
    (void)block;
    OSWakeupThread(&__DVDThreadQueue);
}
