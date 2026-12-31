#include <common.h>

typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);
typedef void (*ISFSCallback)(s32 result, void *ctxt);

typedef struct NANDFileInfo {
    s32 fileDescriptor;
    s32 origFd;
    char origPath[64];
    char tmpPath[64];
    u8 accType;
    u8 stage;
    u8 mark;
} NANDFileInfo;

typedef struct NANDStatus {
    u32 ownerId;
    u16 groupId;
    u8 attribute;
    u8 permission;
} NANDStatus;

struct NANDCommandBlock {
    void *userData;
    NANDCallback callback;
    void *fileInfo;
    void *bytes;
    void *inodes;
    NANDStatus *status;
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
    s32 simpleFlag;
};

extern s32 nandIsInitialized(void);
extern void nandGenerateAbsPath(char *absPath, const char *path);
extern s32 nandIsPrivatePath(const char *path);
extern s32 nandConvertErrorCode(s32 err);
extern void nandGetRelativeName(char *name, const char *path);
extern void nandGetParentDirectory(char *parentDir, const char *absPath);

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern int sprintf(char *buf, const char *fmt, ...);

extern s32 ISFS_Open(const char *path, u32 mode);
extern s32 ISFS_OpenAsync(const char *path, u32 mode, ISFSCallback cb, void *ctxt);
extern s32 ISFS_Close(s32 fd);
extern s32 ISFS_CloseAsync(s32 fd, ISFSCallback cb, void *ctxt);
extern s32 ISFS_CreateDirAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *ctxt);
extern s32 ISFS_GetAttrAsync(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm, ISFSCallback cb, void *ctxt);
extern s32 ISFS_CreateFileAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *ctxt);
extern s32 ISFS_ReadAsync(s32 fd, void *buf, u32 len, ISFSCallback cb, void *ctxt);
extern s32 ISFS_WriteAsync(s32 fd, const void *buf, u32 len, ISFSCallback cb, void *ctxt);
extern s32 ISFS_SeekAsync(s32 fd, s32 offset, s32 whence, ISFSCallback cb, void *ctxt);
extern s32 ISFS_RenameAsync(const char *oldPath, const char *newPath, ISFSCallback cb, void *ctxt);
extern s32 ISFS_DeleteAsync(const char *path, ISFSCallback cb, void *ctxt);

static u32 s_uniqNo;

static s32 nandOpen(const char *path, u8 accType, NANDCommandBlock *block, s32 asyncFlag, s32 privilege);
s32 NANDOpen(const char *path, NANDFileInfo *info, u8 accType);
s32 NANDPrivateOpen(const char *path, NANDFileInfo *info, u8 accType);
s32 NANDOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block);
s32 NANDPrivateOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block);
static void nandOpenCallback(s32 result, void *ctxt);
s32 NANDClose(NANDFileInfo *info);
s32 NANDCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block);
s32 NANDSafeOpenAsync(const char *path, NANDFileInfo *info, u8 accType, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block);
static s32 nandSafeOpenAsync(const char *path, NANDFileInfo *info, u8 accType, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block, s32 privilege);
static void nandSafeOpenCallback(s32 result, void *ctxt);
static void nandReadOpenCallback(s32 result, void *ctxt);
s32 NANDSafeCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block);
static void nandSafeCloseCallback(s32 result, void *ctxt);
static void nandReadCloseCallback(s32 result, void *ctxt);
static void nandCloseCallback(s32 result, void *ctxt);

static s32 nandOpen(const char *path, u8 accType, NANDCommandBlock *block, s32 asyncFlag, s32 privilege) {
    char absPath[64] = "";
    u32 mode = 0;

    nandGenerateAbsPath(absPath, path);
    if (!privilege && nandIsPrivatePath(absPath)) {
        return -102;
    }

    switch (accType) {
        case 3:
            mode = 3;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        default:
            break;
    }

    if (asyncFlag) {
        return ISFS_OpenAsync(absPath, mode, nandOpenCallback, block);
    } else {
        return ISFS_Open(absPath, mode);
    }
}

s32 NANDOpen(const char *path, NANDFileInfo *info, u8 accType) {
    s32 result;

    if (!nandIsInitialized()) {
        return -128;
    }

    result = nandOpen(path, accType, NULL, 0, 0);
    if (result >= 0) {
        info->fileDescriptor = result;
        info->mark = 1;
        return 0;
    }
    return nandConvertErrorCode(result);
}

s32 NANDPrivateOpen(const char *path, NANDFileInfo *info, u8 accType) {
    s32 result;

    if (!nandIsInitialized()) {
        return -128;
    }

    result = nandOpen(path, accType, NULL, 0, 1);
    if (result >= 0) {
        info->fileDescriptor = result;
        info->mark = 1;
        return 0;
    }
    return nandConvertErrorCode(result);
}

s32 NANDOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(nandOpen(path, accType, block, 1, 0));
}

s32 NANDPrivateOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(nandOpen(path, accType, block, 1, 1));
}

static void nandOpenCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result >= 0) {
        ((NANDFileInfo *)b->fileInfo)->fileDescriptor = result;
        ((NANDFileInfo *)b->fileInfo)->stage = 2;
        ((NANDFileInfo *)b->fileInfo)->mark = 1;
        b->callback(0, b);
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

s32 NANDClose(NANDFileInfo *info) {
    s32 result;

    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->mark != 1) {
        return -8;
    }

    result = ISFS_Close(info->fileDescriptor);
    if (result == 0) {
        info->mark = 2;
    }
    return nandConvertErrorCode(result);
}

s32 NANDCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->mark != 1) {
        return -8;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(ISFS_CloseAsync(info->fileDescriptor, nandCloseCallback, block));
}

s32 NANDSafeOpenAsync(const char *path, NANDFileInfo *info, u8 accType, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block) {
    return nandSafeOpenAsync(path, info, accType, buf, length, cb, block, 0);
}

static s32 nandSafeOpenAsync(const char *path, NANDFileInfo *info, u8 accType, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block, s32 privilege) {
    s32 result;

    if (!nandIsInitialized()) {
        return -128;
    }

    info->accType = accType;
    info->stage = 0;
    nandGenerateAbsPath(info->origPath, path);

    if (!privilege && nandIsPrivatePath(info->origPath)) {
        return -1;
    }

    if (accType == 1) {
        block->fileInfo = info;
        block->callback = cb;
        result = ISFS_OpenAsync(info->origPath, 1, nandReadOpenCallback, block);
        if (result == 0) {
            return 0;
        }
        return nandConvertErrorCode(result);
    } else if (accType == 2 || accType == 3) {
        s32 rv = 0;
        block->fileInfo = info;
        block->callback = cb;
        block->state = 0;
        block->copyBuf = buf;
        block->bufLength = length;
        result = ISFS_CreateDirAsync("/tmp/sys", 0, 3, 3, 3, nandSafeOpenCallback, block);
        if (result == 0) {
            rv = 0;
        } else {
            rv = nandConvertErrorCode(result);
        }
        return rv;
    } else {
        return -8;
    }
}

static u32 nandGetUniqueNumber(void) {
    s32 enabled = OSDisableInterrupts();
    u32 ret = s_uniqNo++;
    OSRestoreInterrupts(enabled);
    return ret;
}

static void nandSafeOpenCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result >= 0 || (result == -105 && b->state == 0)) {
        s32 err = -117;
        NANDFileInfo *info = (NANDFileInfo *)b->fileInfo;

        if (b->state == 0) {
            info->stage = 1;
        }

        b->state++;
        if (b->state == 1) {
            err = ISFS_GetAttrAsync(info->origPath, &b->ownerId, &b->groupId, &b->attr, &b->ownerAcc, &b->groupAcc, &b->othersAcc, nandSafeOpenCallback, b);
        } else if (b->state == 2) {
            err = ISFS_OpenAsync(info->origPath, 1, nandSafeOpenCallback, b);
        } else if (b->state == 3) {
            char tmpDir[64];
            info->stage = 2;
            b->uniqNo = nandGetUniqueNumber();
            info->origFd = result;
            sprintf(tmpDir, "%s/%08x", "/tmp/sys", b->uniqNo);
            err = ISFS_CreateDirAsync(tmpDir, 0, 3, 0, 0, nandSafeOpenCallback, b);
        } else if (b->state == 4) {
            char relName[16];
            info->stage = 3;
            nandGetRelativeName(relName, info->origPath);
            sprintf(info->tmpPath, "%s/%08x/%s", "/tmp/sys", b->uniqNo, relName);
            err = ISFS_CreateFileAsync(info->tmpPath, b->attr, b->ownerAcc, b->groupAcc, b->othersAcc, nandSafeOpenCallback, b);
        } else if (b->state == 5) {
            info->stage = 4;
            if (info->accType == 2) {
                err = ISFS_OpenAsync(info->tmpPath, 2, nandSafeOpenCallback, b);
            } else if (info->accType == 3) {
                err = ISFS_OpenAsync(info->tmpPath, 3, nandSafeOpenCallback, b);
            } else {
                err = -117;
            }
        } else if (b->state == 6) {
            info->fileDescriptor = result;
            info->stage = 5;
            b->state = 7;
            err = ISFS_ReadAsync(info->origFd, b->copyBuf, b->bufLength, nandSafeOpenCallback, b);
        } else if (b->state == 7) {
            err = ISFS_ReadAsync(info->origFd, b->copyBuf, b->bufLength, nandSafeOpenCallback, b);
        } else if (b->state == 8) {
            if (result > 0) {
                b->state = 6;
                err = ISFS_WriteAsync(info->fileDescriptor, b->copyBuf, (u32)result, nandSafeOpenCallback, b);
            } else if (result == 0) {
                err = ISFS_SeekAsync(info->fileDescriptor, 0, 0, nandSafeOpenCallback, b);
            }
        } else if (b->state == 9) {
            if (result == 0) {
                info->mark = 3;
                b->callback(nandConvertErrorCode(0), b);
                return;
            } else {
                b->callback(nandConvertErrorCode(result), b);
                return;
            }
        }

        if (err != 0) {
            b->callback(nandConvertErrorCode(err), b);
        }
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

static void nandReadOpenCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result >= 0) {
        ((NANDFileInfo *)b->fileInfo)->fileDescriptor = result;
        ((NANDFileInfo *)b->fileInfo)->stage = 2;
        ((NANDFileInfo *)b->fileInfo)->mark = 3;
        b->callback(0, b);
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

s32 NANDSafeCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block) {
    s32 err = -101;

    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->mark != 3) {
        return -8;
    }

    if (info->accType == 1) {
        block->fileInfo = info;
        block->callback = cb;
        err = ISFS_CloseAsync(info->fileDescriptor, nandReadCloseCallback, block);
    } else if (info->accType == 2 || info->accType == 3) {
        block->fileInfo = info;
        block->callback = cb;
        block->state = 10;
        err = ISFS_CloseAsync(info->fileDescriptor, nandSafeCloseCallback, block);
    } else {
        err = -101;
    }

    return nandConvertErrorCode(err);
}

static void nandSafeCloseCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result == 0) {
        s32 err = -117;
        NANDFileInfo *info = (NANDFileInfo *)b->fileInfo;

        b->state++;
        if (b->state == 11) {
            info->stage = 6;
            err = ISFS_CloseAsync(info->origFd, nandSafeCloseCallback, b);
        } else if (b->state == 12) {
            info->stage = 7;
            err = ISFS_RenameAsync(info->tmpPath, info->origPath, nandSafeCloseCallback, b);
        } else if (b->state == 13) {
            char parentDir[64] = "";
            info->stage = 8;
            nandGetParentDirectory(parentDir, info->tmpPath);
            err = ISFS_DeleteAsync(parentDir, nandSafeCloseCallback, b);
        } else if (b->state == 14) {
            info->stage = 9;
            info->mark = 4;
            b->callback(nandConvertErrorCode(result), b);
            return;
        }

        if (err != 0) {
            b->callback(nandConvertErrorCode(err), b);
        }
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

static void nandReadCloseCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result == 0) {
        ((NANDFileInfo *)b->fileInfo)->stage = 7;
        ((NANDFileInfo *)b->fileInfo)->mark = 4;
    }
    b->callback(nandConvertErrorCode(result), b);
}

static void nandCloseCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;

    if (result == 0) {
        ((NANDFileInfo *)b->fileInfo)->stage = 7;
        ((NANDFileInfo *)b->fileInfo)->mark = 2;
    }
    b->callback(nandConvertErrorCode(result), b);
}
