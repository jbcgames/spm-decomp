#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct ARCHeader {
    u32 magic;
    s32 fstStart;
    s32 fstSize;
    s32 fileStart;
    s32 reserve[4];
} ARCHeader;

typedef struct FSTEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} FSTEntry;

typedef struct ARCHandle {
    void *archiveStartAddr;
    void *FSTStart;
    void *fileStart;
    u32 entryNum;
    char *FSTStringStart;
    u32 FSTLength;
    u32 currDir;
} ARCHandle;

typedef struct ARCFileInfo {
    ARCHandle *handle;
    u32 startOffset;
    u32 length;
} ARCFileInfo;

typedef struct ARCDir {
    ARCHandle *handle;
    u32 entryNum;
    u32 location;
    u32 next;
} ARCDir;

typedef struct ARCDirEntry {
    ARCHandle *handle;
    u32 entryNum;
    BOOL isDir;
    char *name;
} ARCDirEntry;

extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSReport(const char *msg, ...);

/* MSL locale / tolower */
typedef struct __locale_cm {
    u8 pad[0x10];
    const u8 *lower_map_ptr;
} __locale_cm;

typedef struct __locale {
    u8 pad[0x38];
    const __locale_cm *ctype_cmpt_ptr;
} __locale;

extern __locale _current_locale;

static inline int my_tolower(int c) {
    return (c < 0 || c >= 0x100) ? c : (int)_current_locale.ctype_cmpt_ptr->lower_map_ptr[c];
}

#define entryIsDir(fst, i) (((fst)[i].isDirAndStringOff & 0xFF000000) != 0)
#define stringOff(fst, i) ((fst)[i].isDirAndStringOff & 0x00FFFFFF)
#define parentDir(fst, i) ((fst)[i].parentOrPosition)
#define nextDir(fst, i) ((fst)[i].nextEntryOrLength)
#define filePosition(fst, i) ((fst)[i].parentOrPosition)
#define fileLength(fst, i) ((fst)[i].nextEntryOrLength)

BOOL ARCInitHandle(void *arcStart, ARCHandle *handle);
BOOL ARCOpen(ARCHandle *handle, const char *fileName, ARCFileInfo *af);
BOOL ARCFastOpen(ARCHandle *handle, s32 entrynum, ARCFileInfo *af);
s32 ARCConvertPathToEntrynum(ARCHandle *handle, const char *pathPtr);
u32 entryToPath(ARCHandle *handle, u32 entry, char *path, u32 maxlen);
void *ARCGetStartAddrInMem(ARCFileInfo *af);
u32 ARCGetLength(ARCFileInfo *af);
BOOL ARCClose(ARCFileInfo *af);
BOOL ARCChangeDir(ARCHandle *handle, const char *dirName);
BOOL ARCOpenDir(ARCHandle *handle, const char *dirName, ARCDir *dir);
BOOL ARCReadDir(ARCDir *dir, ARCDirEntry *dirent);
BOOL ARCCloseDir(ARCDir *dir);

static BOOL isSame(const char *path, const char *string) {
    while (*string != '\0') {
        if (my_tolower(*path++) != my_tolower(*string++)) {
            return FALSE;
        }
    }
    if (*path == '/' || *path == '\0') {
        return TRUE;
    }
    return FALSE;
}

static u32 myStrncpy(char *dest, const char *src, u32 maxlen) {
    u32 i = maxlen;
    while (i > 0 && *src != '\0') {
        *dest++ = *src++;
        i--;
    }
    return maxlen - i;
}

static BOOL ARCConvertEntrynumToPath(ARCHandle *handle, s32 entrynum, char *path, u32 maxlen) {
    u32 loc = entryToPath(handle, (u32)entrynum, path, maxlen);
    FSTEntry *FstStart = (FSTEntry *)handle->FSTStart;

    if (loc == maxlen) {
        path[maxlen - 1] = '\0';
        return FALSE;
    }

    if (entryIsDir(FstStart, entrynum)) {
        if (loc == maxlen - 1) {
            path[loc] = '\0';
            return FALSE;
        }
        path[loc++] = '/';
    }

    path[loc] = '\0';
    return TRUE;
}

BOOL ARCInitHandle(void *arcStart, ARCHandle *handle) {
    FSTEntry *FSTEntries;
    ARCHeader *arcHeader = (ARCHeader *)arcStart;

    if (arcHeader->magic != 0x55AA382D) {
        OSPanic("arc.c", 74, "ARCInitHandle: bad archive format");
    }

    handle->archiveStartAddr = arcStart;
    handle->FSTStart = FSTEntries = (FSTEntry *)((u32)arcStart + arcHeader->fstStart);
    handle->fileStart = (void *)((u32)arcStart + arcHeader->fileStart);
    handle->entryNum = nextDir(FSTEntries, 0);
    handle->FSTStringStart = (char *)(FSTEntries + handle->entryNum);
    handle->FSTLength = (u32)arcHeader->fstSize;
    handle->currDir = 0;
    return TRUE;
}

BOOL ARCOpen(ARCHandle *handle, const char *fileName, ARCFileInfo *af) {
    s32 entrynum;
    char currentDir[128];
    FSTEntry *FSTEntries = (FSTEntry *)handle->FSTStart;

    entrynum = ARCConvertPathToEntrynum(handle, fileName);
    if (entrynum < 0) {
        ARCConvertEntrynumToPath(handle, (s32)handle->currDir, currentDir, sizeof(currentDir));
        OSReport("Warning: ARCOpen(): file '%s' was not found under %s in the archive.\n",
                 fileName, currentDir);
        return FALSE;
    }

    if (entrynum < 0 || entryIsDir(FSTEntries, entrynum)) {
        return FALSE;
    }

    af->handle = handle;
    af->startOffset = filePosition(FSTEntries, entrynum);
    af->length = fileLength(FSTEntries, entrynum);
    return TRUE;
}

BOOL ARCFastOpen(ARCHandle *handle, s32 entrynum, ARCFileInfo *af) {
    FSTEntry *FSTEntries = (FSTEntry *)handle->FSTStart;

    if (entrynum < 0 || (u32)entrynum >= handle->entryNum || entryIsDir(FSTEntries, entrynum)) {
        return FALSE;
    }

    af->handle = handle;
    af->startOffset = filePosition(FSTEntries, entrynum);
    af->length = fileLength(FSTEntries, entrynum);
    return TRUE;
}

s32 ARCConvertPathToEntrynum(ARCHandle *handle, const char *pathPtr) {
    const char *ptr;
    char *stringPtr;
    BOOL isDir;
    u32 length;
    u32 dirLookAt = handle->currDir;
    FSTEntry *FSTEntries = (FSTEntry *)handle->FSTStart;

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
                    dirLookAt = parentDir(FSTEntries, dirLookAt);
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)parentDir(FSTEntries, dirLookAt);
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
        }

        isDir = (*ptr == '\0') ? FALSE : TRUE;
        length = (u32)(ptr - pathPtr);

        {
            u32 end = nextDir(FSTEntries, dirLookAt);
            ptr = pathPtr;
            dirLookAt++;
            while (dirLookAt < end) {
                while (1) {
                    if (entryIsDir(FSTEntries, dirLookAt) || isDir == FALSE) {
                        stringPtr = handle->FSTStringStart + stringOff(FSTEntries, dirLookAt);
                        if (stringPtr[0] == '.' && stringPtr[1] == '\0') {
                            dirLookAt++;
                            continue;
                        }
                        if (isSame(ptr, stringPtr) == TRUE) {
                            goto hier;
                        }
                    }
                    break;
                }
                if (entryIsDir(FSTEntries, dirLookAt)) {
                    dirLookAt = nextDir(FSTEntries, dirLookAt);
                } else {
                    dirLookAt++;
                }
            }
            return -1;
        }

    hier:
        if (!isDir) {
            return (s32)dirLookAt;
        }
        pathPtr += length + 1;
    }
}

u32 entryToPath(ARCHandle *handle, u32 entry, char *path, u32 maxlen) {
    char *name;
    u32 loc;
    FSTEntry *FstStart = (FSTEntry *)handle->FSTStart;

    if (entry == 0) {
        return 0;
    }

    name = handle->FSTStringStart + stringOff(FstStart, entry);
    loc = entryToPath(handle, parentDir(FstStart, entry), path, maxlen);
    if (loc == maxlen) {
        return loc;
    }

    *(path + loc++) = '/';
    loc += myStrncpy(path + loc, name, maxlen - loc);
    return loc;
}

void *ARCGetStartAddrInMem(ARCFileInfo *af) {
    return (void *)((u32)af->handle->archiveStartAddr + af->startOffset);
}

u32 ARCGetLength(ARCFileInfo *af) {
    return af->length;
}

BOOL ARCClose(ARCFileInfo *af) {
    (void)af;
    return TRUE;
}

BOOL ARCChangeDir(ARCHandle *handle, const char *dirName) {
    s32 entry = ARCConvertPathToEntrynum(handle, dirName);
    FSTEntry *FstStart = (FSTEntry *)handle->FSTStart;

    if (entry < 0 || !entryIsDir(FstStart, entry)) {
        return FALSE;
    }
    handle->currDir = (u32)entry;
    return TRUE;
}

BOOL ARCOpenDir(ARCHandle *handle, const char *dirName, ARCDir *dir) {
    s32 entry = ARCConvertPathToEntrynum(handle, dirName);
    FSTEntry *FstStart = (FSTEntry *)handle->FSTStart;

    if (entry < 0 || !entryIsDir(FstStart, entry)) {
        return FALSE;
    }
    dir->handle = handle;
    dir->entryNum = (u32)entry;
    dir->location = (u32)entry + 1;
    dir->next = nextDir(FstStart, entry);
    return TRUE;
}

BOOL ARCReadDir(ARCDir *dir, ARCDirEntry *dirent) {
    u32 loc;
    FSTEntry *FstStart;
    ARCHandle *handle;

    loc = dir->location;
    handle = dir->handle;
    FstStart = (FSTEntry *)handle->FSTStart;

    while (1) {
        if ((loc <= dir->entryNum) || (dir->next <= loc)) {
            return FALSE;
        }
        dirent->handle = handle;
        dirent->entryNum = loc;
        dirent->isDir = entryIsDir(FstStart, loc);
        dirent->name = handle->FSTStringStart + stringOff(FstStart, loc);
        if (dirent->name[0] == '.' && dirent->name[1] == '\0') {
            loc++;
            continue;
        }
        break;
    }

    dir->location = entryIsDir(FstStart, loc) ? nextDir(FstStart, loc) : loc + 1;
    return TRUE;
}

BOOL ARCCloseDir(ARCDir *dir) {
    (void)dir;
    return TRUE;
}
