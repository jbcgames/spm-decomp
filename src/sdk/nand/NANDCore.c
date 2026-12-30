#include <common.h>

typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);
typedef void (*ISFSCallback)(s32 result, void *ctxt);
typedef s32 (*OSShutdownFunction)(s32 final, u32 event);

typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

typedef struct IOSIoVector {
    void *base;
    u32 length;
} IOSIoVector;

typedef struct NANDBanner {
    u32 signature;
    u32 flag;
    u16 iconSpeed;
    u8 reserved[22];
    u16 comment[2][32];
    u8 bannerTexture[0x6000];
    u8 iconTexture[8][0x1200];
} NANDBanner;

struct NANDCommandBlock {
    void *userData;
    NANDCallback callback;
    void *fileInfo;
    void *bytes;
    void *inodes;
    void *status;
    u32 ownerId;
    u16 groupId;
    u8 nextStage;
    u32 attr;
    u32 ownerAcc;
    u32 groupAcc;
    u32 othersAcc;
    u32 num;
    char absPath[64];
    u32 *length;
    u32 *pos;
    s32 state;
    void *copyBuf;
    u32 bufLength;
    u8 *type;
    u32 uniqNo;
    u32 reqBlocks;
    u32 reqInodes;
    u32 *answer;
    u32 homeBlocks;
    u32 homeInodes;
    u32 userBlocks;
    u32 userInodes;
    u32 workBlocks;
    u32 workInodes;
    const char **dir;
};

extern u32 strlen(const char *s);
extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, u32 n);
extern s32 strcmp(const char *s1, const char *s2);
extern s32 strncmp(const char *s1, const char *s2, u32 n);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *dst, s32 val, u32 n);
extern s32 wcscmp(const u16 *s1, const u16 *s2);
extern u16 *wcsncpy(u16 *dst, const u16 *src, u32 n);

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern s64 OSGetTime(void);
extern void OSReport(const char *msg, ...);
extern void OSRegisterVersion(const char *id);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);

extern s32 ISFS_OpenLib(void);
extern s32 ISFS_ReadDir(const char *path, char *nameList, u32 *num);
extern s32 ISFS_ReadDirAsync(const char *path, char *nameList, u32 *num, ISFSCallback cb, void *ctxt);
extern s32 ISFS_ShutdownAsync(ISFSCallback cb, void *ctxt);

extern s32 IOS_Open(const char *path, u32 mode);
extern s32 IOS_Close(s32 fd);
extern s32 IOS_Ioctlv(s32 fd, s32 cmd, s32 readCount, s32 writeCount, IOSIoVector *vec);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

static const char *__NANDVersion = "<< RVL_SDK - NAND \trelease build: Dec 11 2006 16:08:25 (0x4199_60831) >>";

static s32 s_libState;
static char s_currentDir[64] = "/";
static char s_homeDir[64];

static s32 nandOnShutdown(s32 final, u32 event);
static void nandShutdownCallback(s32 result, void *arg);
static s32 _ES_GetDataDir(s32 *fd, u64 titleId, char *path);

static OSShutdownFunctionInfo s_shutdownFuncInfo = {
    nandOnShutdown,
    255,
    NULL,
    NULL,
};

void nandRemoveTailToken(char *newp, const char *oldp);
void nandGetHeadToken(char *token, char *newp, const char *oldp);
void nandGetRelativeName(char *name, const char *path);
void nandConvertPath(char *abs, const char *dir, const char *rel);
s32 nandIsPrivatePath(const char *path);
s32 nandIsUnderPrivatePath(const char *path);
s32 nandIsInitialized(void);
void nandReportErrorCode(s32 err);
s32 nandConvertErrorCode(s32 err);
void nandGenerateAbsPath(char *abs, const char *path);
void nandGetParentDirectory(char *parentDir, const char *absPath);
s32 NANDInit(void);
s32 nandChangeDir(const char *path, NANDCommandBlock *block, s32 async_flag, s32 privilege);
s32 NANDChangeDirAsync(const char *path, NANDCallback cb, NANDCommandBlock *block);
void nandChangeDirCallback(s32 result, void *arg);
s32 NANDGetHomeDir(char *path);
void nandCallback(s32 result, void *arg);
s32 nandGetType(const char *path, u8 *type, NANDCommandBlock *block, s32 async_flag, s32 privilege);
s32 NANDPrivateGetTypeAsync(const char *path, u8 *type, NANDCallback cb, NANDCommandBlock *block);
void nandGetTypeCallback(s32 result, void *arg);
const char *nandGetHomeDir(void);
void NANDInitBanner(NANDBanner *banner, u32 flag, const u16 *title, const u16 *comment);

void nandRemoveTailToken(char *newp, const char *oldp) {
    s32 i;
    if (oldp[0] == '/' && oldp[1] == '\0') {
        newp[0] = '/';
        newp[1] = '\0';
        return;
    }
    for (i = (s32)strlen(oldp) - 1; i >= 0; i--) {
        if (oldp[i] == '/') {
            if (i != 0) {
                strncpy(newp, oldp, (u32)i);
                newp[i] = '\0';
                break;
            } else {
                newp[0] = '/';
                newp[1] = '\0';
                break;
            }
        }
    }
}

void nandGetHeadToken(char *token, char *newp, const char *oldp) {
    u32 i;
    for (i = 0; i <= strlen(oldp); i++) {
        if (oldp[i] == '/') {
            strncpy(token, oldp, i);
            *(i + token) = '\0';
            if (oldp[i + 1] == '\0') {
                *newp = '\0';
            } else {
                strcpy(newp, (i + oldp) + 1);
            }
            break;
        } else if (oldp[i] == '\0') {
            strncpy(token, oldp, i);
            token[i] = '\0';
            *newp = '\0';
            break;
        }
    }
}

void nandGetRelativeName(char *name, const char *path) {
    s32 i;
    if (strcmp("/", path) == 0) {
        strcpy(name, "");
        return;
    }
    for (i = (s32)strlen(path) - 1; i >= 0; i--) {
        if (path[i] == '/') {
            break;
        }
    }
    strcpy(name, path + i + 1);
}

void nandConvertPath(char *abs, const char *dir, const char *rel) {
    char token[128];
    char newrel[128];

    if (strlen(rel) == 0) {
        strcpy(abs, dir);
        return;
    }

    nandGetHeadToken(token, newrel, rel);

    if (strcmp(token, ".") == 0) {
        nandConvertPath(abs, dir, newrel);
    } else if (strcmp(token, "..") == 0) {
        char newdir[128];
        nandRemoveTailToken(newdir, dir);
        nandConvertPath(abs, newdir, newrel);
    } else if (token[0] == '\0') {
        nandConvertPath(abs, dir, newrel);
    } else {
        char newdir[128];
        if (strcmp(dir, "/") == 0) {
            sprintf(newdir, "/%s", token);
        } else {
            sprintf(newdir, "%s/%s", dir, token);
        }
        nandConvertPath(abs, newdir, newrel);
    }
}

static inline s32 nandIsRelativePath(const char *path) {
    if (*path == '/') {
        return 0;
    } else {
        return 1;
    }
}

s32 nandIsPrivatePath(const char *path) {
    return strncmp(path, "/shared2", 8) == 0;
}

s32 nandIsUnderPrivatePath(const char *path) {
    if (strncmp(path, "/shared2/", 9) == 0 && path[9] != '\0') {
        return 1;
    }
    return 0;
}

s32 nandIsInitialized(void) {
    return s_libState == 2 ? 1 : 0;
}

#pragma dont_inline on
void nandReportErrorCode(s32 err) {
    (void)err;
}
#pragma dont_inline off

s32 nandConvertErrorCode(s32 err) {
    const s32 errorMap[] = {
        0, 0,
        -102, -1,
        -103, -4,
        -114, -5,
        -105, -6,
        -116, -15,
        -101, -8,
        -108, -9,
        -109, -10,
        -107, -11,
        -106, -12,
        -115, -13,
        -104, -64,
        -111, -14,
        -117, -64,
        -118, -3,
        -119, -128,
        -1, -1,
        -2, -6,
        -3, -64,
        -4, -8,
        -5, -64,
        -6, -12,
        -7, -64,
        -8, -3,
        -9, -64,
        -10, -64,
        -11, -64,
        -12, -5,
        -13, -64,
        -14, -64,
        -15, -64,
        -16, -64,
        -17, -64,
        -18, -64,
        -19, -64,
        -20, -64,
        -21, -64,
        -22, -2,
        -23, -64,
    };
    s32 i = 0;

    if (err >= 0) {
        return err;
    }
    for (; i < (s32)(sizeof(errorMap) / sizeof(errorMap[0])); i += 2) {
        if (err == errorMap[i]) {
            nandReportErrorCode(err);
            return errorMap[(u32)(i + 1)];
        }
    }
    OSReport("CAUTION!  Unexpected error code [%d] was found.\n", err);
    nandReportErrorCode(err);
    return -64;
}

void nandGenerateAbsPath(char *abs, const char *path) {
    u32 len;
    if (strlen(path) == 0) {
        strcpy(abs, "");
    } else if (nandIsRelativePath(path)) {
        nandConvertPath(abs, s_currentDir, path);
    } else {
        strcpy(abs, path);
        len = strlen(abs);
        if (len != 0) {
            if (abs[len - 1] == '/' && len - 1 != 0) {
                abs[len - 1] = '\0';
            }
        }
    }
}

void nandGetParentDirectory(char *parentDir, const char *absPath) {
    s32 i;
    for (i = (s32)strlen(absPath); i >= 0; i--) {
        if (absPath[i] == '/') {
            break;
        }
    }
    if (i == 0) {
        strcpy(parentDir, "/");
    } else {
        strncpy(parentDir, absPath, (u32)i);
        parentDir[i] = '\0';
    }
}

s32 NANDInit(void) {
    s32 enabled = OSDisableInterrupts();

    if (s_libState == 1) {
        OSRestoreInterrupts(enabled);
        return -3;
    } else if (s_libState == 2) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    s_libState = 1;
    OSRestoreInterrupts(enabled);

    {
        s32 result = ISFS_OpenLib();
        if (result == 0) {
            s32 fd = IOS_Open("/dev/es", 0);
            if (fd >= 0) {
                u64 titleId;
                IOSIoVector vec __attribute__((aligned(32)));
                vec.base = &titleId;
                vec.length = sizeof(titleId);
                result = IOS_Ioctlv(fd, 0x20, 0, 1, &vec);
                if (result == 0) {
                    result = _ES_GetDataDir(&fd, titleId, s_homeDir);
                }
                if (result == 0) {
                    strcpy(s_currentDir, s_homeDir);
                }
                IOS_Close(fd);
            }
            OSRegisterShutdownFunction(&s_shutdownFuncInfo);
            enabled = OSDisableInterrupts();
            s_libState = 2;
            OSRestoreInterrupts(enabled);
            OSRegisterVersion(__NANDVersion);
            return 0;
        } else {
            enabled = OSDisableInterrupts();
            s_libState = 0;
            OSRestoreInterrupts(enabled);
            return nandConvertErrorCode(result);
        }
    }
}

static s32 nandOnShutdown(s32 final, u32 event) {
    if (!final) {
        if (event == 2) {
            volatile s32 flag = 0;
            s64 start = OSGetTime();
            ISFS_ShutdownAsync(nandShutdownCallback, (void *)&flag);
            while (OSGetTime() - start < (s64)(OS_TIMER_CLOCK / 2)) {
                if (flag) {
                    break;
                }
            }
        }
        return 1;
    }
    return 1;
}

static void nandShutdownCallback(s32 result, void *arg) {
    (void)result;
    *(s32 *)arg = 1;
}

s32 nandChangeDir(const char *path, NANDCommandBlock *block, s32 async_flag, s32 privilege) {
    char absPath[64] = "";
    nandGenerateAbsPath(absPath, path);
    if (!privilege && nandIsPrivatePath(absPath)) {
        return -102;
    }
    strcpy(block->absPath, absPath);
    if (async_flag) {
        return ISFS_ReadDirAsync(absPath, NULL, &block->num, nandChangeDirCallback, block);
    } else {
        u32 num = 0;
        s32 err = ISFS_ReadDir(absPath, NULL, &num);
        if (err == 0) {
            s32 enabled = OSDisableInterrupts();
            strcpy(s_currentDir, absPath);
            OSRestoreInterrupts(enabled);
        }
        return err;
    }
}

s32 NANDChangeDirAsync(const char *path, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandChangeDir(path, block, 1, 0));
}

void nandChangeDirCallback(s32 result, void *arg) {
    NANDCommandBlock *b = (NANDCommandBlock *)arg;
    if (result == 0) {
        s32 enabled = OSDisableInterrupts();
        strcpy(s_currentDir, b->absPath);
        OSRestoreInterrupts(enabled);
    }
    b->callback(nandConvertErrorCode(result), b);
}

s32 NANDGetHomeDir(char *path) {
    if (!nandIsInitialized()) {
        return -128;
    }
    strcpy(path, s_homeDir);
    return 0;
}

void nandCallback(s32 result, void *arg) {
    NANDCommandBlock *b = (NANDCommandBlock *)arg;
    b->callback(nandConvertErrorCode(result), b);
}

s32 nandGetType(const char *path, u8 *type, NANDCommandBlock *block, s32 async_flag, s32 privilege) {
    char absPath[64] = "";
    if (strlen(path) == 0) {
        return -101;
    }
    if (async_flag) {
        nandGenerateAbsPath(block->absPath, path);
        if (!privilege && nandIsUnderPrivatePath(block->absPath)) {
            return -102;
        }
        block->type = type;
        return ISFS_ReadDirAsync(block->absPath, NULL, &block->num, nandGetTypeCallback, block);
    } else {
        u32 num = 0;
        s32 err;
        nandGenerateAbsPath(absPath, path);
        if (!privilege && nandIsUnderPrivatePath(absPath)) {
            return -102;
        }
        err = ISFS_ReadDir(absPath, NULL, &num);
        if (err == 0 || err == -102) {
            *type = 2;
            err = 0;
        } else if (err == -101) {
            *type = 1;
            err = 0;
        }
        return err;
    }
}

s32 NANDPrivateGetTypeAsync(const char *path, u8 *type, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandGetType(path, type, block, 1, 1));
}

void nandGetTypeCallback(s32 result, void *arg) {
    NANDCommandBlock *b = (NANDCommandBlock *)arg;
    if (result == 0 || result == -102) {
        *b->type = 2;
        result = 0;
    } else if (result == -101) {
        *b->type = 1;
        result = 0;
    }
    b->callback(nandConvertErrorCode(result), b);
}

const char *nandGetHomeDir(void) {
    return s_homeDir;
}

void NANDInitBanner(NANDBanner *banner, u32 flag, const u16 *title, const u16 *comment) {
    memset(banner, 0, sizeof(NANDBanner));
    banner->signature = 'WIBN';
    banner->flag = flag;
    if (wcscmp(title, (const u16 *)L"") == 0) {
        wcsncpy(banner->comment[0], (const u16 *)L" ", 32);
    } else {
        wcsncpy(banner->comment[0], title, 32);
    }
    if (wcscmp(comment, (const u16 *)L"") == 0) {
        wcsncpy(banner->comment[1], (const u16 *)L" ", 32);
    } else {
        wcsncpy(banner->comment[1], comment, 32);
    }
}

static s32 _ES_GetDataDir(s32 *fd, u64 titleId, char *path) {
    IOSIoVector vec[2] __attribute__((aligned(32)));
    u64 id __attribute__((aligned(32)));

    if (*fd < 0 || path == NULL) {
        return -1017;
    }
    if ((u32)path & 31) {
        return -1017;
    }
    id = titleId;
    vec[0].base = &id;
    vec[0].length = sizeof(id);
    vec[1].base = path;
    vec[1].length = 30;
    return IOS_Ioctlv(*fd, 0x1D, 1, 1, vec);
}
