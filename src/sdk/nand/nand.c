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
};

extern s32 nandIsInitialized(void);
extern void nandGenerateAbsPath(char *absPath, const char *path);
extern s32 nandIsPrivatePath(const char *path);
extern s32 nandIsUnderPrivatePath(const char *path);
extern s32 nandConvertErrorCode(s32 err);
extern void nandCallback(s32 result, void *ctxt);

extern s32 ISFS_CreateFile(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
extern s32 ISFS_CreateFileAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *ctxt);
extern s32 ISFS_Delete(const char *path);
extern s32 ISFS_DeleteAsync(const char *path, ISFSCallback cb, void *ctxt);
extern s32 ISFS_Read(s32 fd, void *buf, u32 len);
extern s32 ISFS_ReadAsync(s32 fd, void *buf, u32 len, ISFSCallback cb, void *ctxt);
extern s32 ISFS_Write(s32 fd, const void *buf, u32 len);
extern s32 ISFS_WriteAsync(s32 fd, const void *buf, u32 len, ISFSCallback cb, void *ctxt);
extern s32 ISFS_SeekAsync(s32 fd, s32 offset, s32 whence, ISFSCallback cb, void *ctxt);
extern s32 ISFS_CreateDir(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
extern s32 ISFS_CreateDirAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *ctxt);
extern s32 ISFS_GetAttr(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm);
extern s32 ISFS_GetAttrAsync(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm, ISFSCallback cb, void *ctxt);

s32 nandCreate(const char *path, u8 perm, u8 attr, NANDCommandBlock *block, s32 async_flag, s32 privilege);
s32 NANDCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block);
s32 NANDPrivateCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block);
s32 NANDDelete(const char *path);
s32 NANDDeleteAsync(const char *path, NANDCallback cb, NANDCommandBlock *block);
s32 NANDPrivateDeleteAsync(const char *path, NANDCallback cb, NANDCommandBlock *block);
s32 NANDRead(NANDFileInfo *info, void *buf, u32 length);
s32 NANDReadAsync(NANDFileInfo *info, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block);
s32 NANDWrite(NANDFileInfo *info, const void *buf, u32 length);
s32 NANDWriteAsync(NANDFileInfo *info, const void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block);
s32 NANDSeekAsync(NANDFileInfo *info, s32 offset, s32 whence, NANDCallback cb, NANDCommandBlock *block);
s32 nandCreateDir(const char *path, u8 perm, u8 attr, NANDCommandBlock *block, s32 async_flag, s32 privilege);
s32 NANDPrivateCreateDirAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block);
#pragma dont_inline on
void nandComposePerm(u8 *perm, u32 ownerAcc, u32 groupAcc, u32 othersAcc);
void nandSplitPerm(u8 perm, u32 *ownerAcc, u32 *groupAcc, u32 *othersAcc);
#pragma dont_inline off
s32 nandGetStatus(const char *path, NANDStatus *stat, NANDCommandBlock *block, s32 async_flag, s32 privilege);
void nandGetStatusCallback(s32 result, void *ctxt);
s32 NANDPrivateGetStatusAsync(const char *path, NANDStatus *stat, NANDCallback cb, NANDCommandBlock *block);

s32 nandCreate(const char *path, u8 perm, u8 attr, NANDCommandBlock *block, s32 async_flag, s32 privilege) {
    char absPath[64] = "";
    u32 owner = 0;
    u32 group = 0;
    u32 others = 0;

    nandGenerateAbsPath(absPath, path);
    if (!privilege && nandIsPrivatePath(absPath)) {
        return -102;
    }
    if ((perm & 0x10) == 0) {
        return -101;
    }
    nandSplitPerm(perm, &owner, &group, &others);

    if (async_flag) {
        return ISFS_CreateFileAsync(absPath, attr, owner, group, others, nandCallback, block);
    }
    return ISFS_CreateFile(absPath, attr, owner, group, others);
}

s32 NANDCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandCreate(path, perm, attr, block, 1, 0));
}

s32 NANDPrivateCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandCreate(path, perm, attr, block, 1, 1));
}

s32 NANDDelete(const char *path) {
    char absPath[64];
    s32 err;

    if (!nandIsInitialized()) {
        return -128;
    }
    {
        char tmp[64] = "";
        nandGenerateAbsPath(tmp, path);
        if (nandIsPrivatePath(tmp)) {
            err = -102;
        } else {
            err = ISFS_Delete(tmp);
        }
    }
    (void)absPath;
    return nandConvertErrorCode(err);
}

s32 NANDDeleteAsync(const char *path, NANDCallback cb, NANDCommandBlock *block) {
    s32 err;
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    {
        char absPath[64] = "";
        nandGenerateAbsPath(absPath, path);
        if (nandIsPrivatePath(absPath)) {
            err = -102;
        } else {
            err = ISFS_DeleteAsync(absPath, nandCallback, block);
        }
    }
    return nandConvertErrorCode(err);
}

s32 NANDPrivateDeleteAsync(const char *path, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    {
        char absPath[64] = "";
        nandGenerateAbsPath(absPath, path);
        return nandConvertErrorCode(ISFS_DeleteAsync(absPath, nandCallback, block));
    }
}

s32 NANDRead(NANDFileInfo *info, void *buf, u32 length) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(ISFS_Read(info->fileDescriptor, buf, length));
}

s32 NANDReadAsync(NANDFileInfo *info, void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(ISFS_ReadAsync(info->fileDescriptor, buf, length, nandCallback, block));
}

s32 NANDWrite(NANDFileInfo *info, const void *buf, u32 length) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(ISFS_Write(info->fileDescriptor, buf, length));
}

s32 NANDWriteAsync(NANDFileInfo *info, const void *buf, u32 length, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(ISFS_WriteAsync(info->fileDescriptor, buf, length, nandCallback, block));
}

s32 NANDSeekAsync(NANDFileInfo *info, s32 offset, s32 whence, NANDCallback cb, NANDCommandBlock *block) {
    s32 isfsWhence;
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    isfsWhence = -1;
    switch (whence) {
    case 0:
        isfsWhence = 0;
        break;
    case 1:
        isfsWhence = 1;
        break;
    case 2:
        isfsWhence = 2;
        break;
    default:
        break;
    }
    return nandConvertErrorCode(ISFS_SeekAsync(info->fileDescriptor, offset, isfsWhence, nandCallback, block));
}

s32 nandCreateDir(const char *path, u8 perm, u8 attr, NANDCommandBlock *block, s32 async_flag, s32 privilege) {
    char absPath[64] = "";
    u32 owner, group, others;

    nandGenerateAbsPath(absPath, path);
    if (!privilege && nandIsPrivatePath(absPath)) {
        return -102;
    }
    if ((perm & 0x10) == 0) {
        return -101;
    }
    owner = 0;
    group = 0;
    others = 0;
    nandSplitPerm(perm, &owner, &group, &others);

    if (async_flag) {
        return ISFS_CreateDirAsync(absPath, attr, owner, group, others, nandCallback, block);
    }
    return ISFS_CreateDir(absPath, attr, owner, group, others);
}

s32 NANDPrivateCreateDirAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandCreateDir(path, perm, attr, block, 1, 1));
}

#pragma dont_inline on
void nandComposePerm(u8 *perm, u32 ownerAcc, u32 groupAcc, u32 othersAcc) {
    u32 p = 0;
    if (ownerAcc & 1) p |= 0x10;
    if (ownerAcc & 2) p |= 0x20;
    if (groupAcc & 1) p |= 0x04;
    if (groupAcc & 2) p |= 0x08;
    if (othersAcc & 1) p |= 0x01;
    if (othersAcc & 2) p |= 0x02;
    *perm = (u8)p;
}

void nandSplitPerm(u8 perm, u32 *ownerAcc, u32 *groupAcc, u32 *othersAcc) {
    *ownerAcc = 0;
    *groupAcc = 0;
    *othersAcc = 0;
    if (perm & 0x10) *ownerAcc |= 1;
    if (perm & 0x20) *ownerAcc |= 2;
    if (perm & 0x04) *groupAcc |= 1;
    if (perm & 0x08) *groupAcc |= 2;
    if (perm & 0x01) *othersAcc |= 1;
    if (perm & 0x02) *othersAcc |= 2;
}

#pragma dont_inline off
s32 nandGetStatus(const char *path, NANDStatus *stat, NANDCommandBlock *block, s32 async_flag, s32 privilege) {
    char absPath[64] = "";

    nandGenerateAbsPath(absPath, path);
    if (!privilege && nandIsUnderPrivatePath(absPath)) {
        return -102;
    }
    if (async_flag) {
        return ISFS_GetAttrAsync(absPath, &stat->ownerId, &stat->groupId,
                                 &block->attr, &block->ownerAcc, &block->groupAcc, &block->othersAcc,
                                 nandGetStatusCallback, block);
    } else {
        u32 attr = 0, ownerAcc = 0, groupAcc = 0, othersAcc = 0;
        s32 err = ISFS_GetAttr(absPath, &stat->ownerId, &stat->groupId,
                               &attr, &ownerAcc, &groupAcc, &othersAcc);
        if (err == 0) {
            nandComposePerm(&stat->permission, ownerAcc, groupAcc, othersAcc);
            stat->attribute = (u8)attr;
        }
        return err;
    }
}

void nandGetStatusCallback(s32 result, void *ctxt) {
    NANDCommandBlock *b = (NANDCommandBlock *)ctxt;
    if (result == 0) {
        NANDStatus *s = b->status;
        s->attribute = (u8)b->attr;
        nandComposePerm(&s->permission, b->ownerAcc, b->groupAcc, b->othersAcc);
    }
    b->callback(nandConvertErrorCode(result), b);
}

s32 NANDPrivateGetStatusAsync(const char *path, NANDStatus *stat, NANDCallback cb, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    block->status = stat;
    return nandConvertErrorCode(nandGetStatus(path, stat, block, 1, 1));
}
