#include <common.h>

typedef s32 (*ISFSCallback)(s32 result, void *arg);

typedef struct IOSIoVector {
    void *base;
    u32 length;
} IOSIoVector;

typedef struct FSAttr {
    u32 ownerId;
    u16 groupId;
    char path[64];
    u8 ownerPerm;
    u8 groupPerm;
    u8 otherPerm;
    u8 attr;
} FSAttr;

typedef struct FSRename {
    char oldPath[64];
    char newPath[64];
} FSRename;

typedef struct ISFSCmd {
    union {
        u8 buf[0x100];
        FSAttr attr;
        FSRename rename;
        IOSIoVector ioVec[4];
    } u;
    ISFSCallback cb;
    void *cbArg;
    u32 func;
    void *arg0;
    void *arg1;
    void *arg2;
    void *arg3;
    void *arg4;
    void *arg5;
    u8 pad[0x1C];
} ISFSCmd;

extern void *IPCGetBufferLo(void);
extern void *IPCGetBufferHi(void);
extern void IPCSetBufferLo(void *addr);
extern void OSReport(const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern u32 strnlen(const char *s, u32 maxlen);
extern void *memcpy(void *dst, const void *src, u32 n);
extern s32 IOS_Open(const char *path, u32 flags);
extern s32 IOS_OpenAsync(const char *path, u32 flags, ISFSCallback cb, void *arg);
extern s32 IOS_Close(s32 fd);
extern s32 IOS_CloseAsync(s32 fd, ISFSCallback cb, void *arg);
extern s32 IOS_Read(s32 fd, void *buf, u32 len);
extern s32 IOS_ReadAsync(s32 fd, void *buf, u32 len, ISFSCallback cb, void *arg);
extern s32 IOS_Write(s32 fd, const void *buf, u32 len);
extern s32 IOS_WriteAsync(s32 fd, const void *buf, u32 len, ISFSCallback cb, void *arg);
extern s32 IOS_SeekAsync(s32 fd, s32 offset, s32 whence, ISFSCallback cb, void *arg);
extern s32 IOS_Ioctl(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen);
extern s32 IOS_IoctlAsync(s32 fd, s32 cmd, void *in, u32 inLen, void *out, u32 outLen, ISFSCallback cb, void *arg);
extern s32 IOS_Ioctlv(s32 fd, s32 cmd, u32 inCount, u32 outCount, IOSIoVector *vec);
extern s32 IOS_IoctlvAsync(s32 fd, s32 cmd, u32 inCount, u32 outCount, IOSIoVector *vec, ISFSCallback cb, void *arg);
extern s32 iosCreateHeap(void *ptr, u32 size);
extern void *iosAllocAligned(s32 id, u32 size, u32 align);
extern s32 iosFree(s32 id, void *ptr);

#define ROUNDUP32(x) (((u32)(x) + 31) & ~31u)

static s32 __fsFd = -1;
static char *__devfs;
static u32 __isfsBusy;
static s32 hId;

s32 ISFS_OpenLib(void);
static s32 _isfsFuncCb(s32 result, void *arg);
s32 ISFS_CreateDir(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
s32 ISFS_CreateDirAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *arg);
s32 ISFS_ReadDir(const char *path, char *nameList, u32 *num);
s32 ISFS_ReadDirAsync(const char *path, char *nameList, u32 *num, ISFSCallback cb, void *arg);
s32 ISFS_GetAttr(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm);
s32 ISFS_GetAttrAsync(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm, ISFSCallback cb, void *arg);
s32 ISFS_Delete(const char *path);
s32 ISFS_DeleteAsync(const char *path, ISFSCallback cb, void *arg);
s32 ISFS_RenameAsync(const char *oldPath, const char *newPath, ISFSCallback cb, void *arg);
s32 ISFS_GetUsageAsync(const char *path, u32 *blocks, u32 *inodes, ISFSCallback cb, void *arg);
s32 ISFS_CreateFile(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm);
s32 ISFS_CreateFileAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *arg);
s32 ISFS_Open(const char *path, u32 mode);
s32 ISFS_OpenAsync(const char *path, u32 mode, ISFSCallback cb, void *arg);
s32 ISFS_SeekAsync(s32 fd, s32 offset, s32 whence, ISFSCallback cb, void *arg);
s32 ISFS_Read(s32 fd, void *buf, u32 len);
s32 ISFS_ReadAsync(s32 fd, void *buf, u32 len, ISFSCallback cb, void *arg);
s32 ISFS_Write(s32 fd, const void *buf, u32 len);
s32 ISFS_WriteAsync(s32 fd, const void *buf, u32 len, ISFSCallback cb, void *arg);
s32 ISFS_Close(s32 fd);
s32 ISFS_CloseAsync(s32 fd, ISFSCallback cb, void *arg);
s32 ISFS_ShutdownAsync(ISFSCallback cb, void *arg);

static void freeCmd(ISFSCmd *cmd) {
    if (cmd != NULL) {
        iosFree(hId, cmd);
    }
}

s32 ISFS_OpenLib(void) {
    static void *lo;
    static void *hi;
    static s32 firstFl = 1;
    s32 rv = 0;
    void *ptr;

    if (firstFl) {
        lo = IPCGetBufferLo();
        hi = IPCGetBufferHi();
    }

    __devfs = (char *)ROUNDUP32(lo);
    if (firstFl && (u8 *)__devfs + 0x40 > (u8 *)hi) {
        OSReport("APP ERROR: Not enough IPC arena\n");
        rv = -22;
        goto out;
    }

    strcpy(__devfs, "/dev/fs");
    __fsFd = IOS_Open(__devfs, 0);
    if (__fsFd < 0) {
        rv = __fsFd;
        goto out;
    }

    ptr = __devfs;
    if (firstFl && (u8 *)ptr + 0x1540 > (u8 *)hi) {
        OSReport("APP ERROR: Not enough IPC arena\n");
        rv = -22;
        goto out;
    }

    if (firstFl) {
        IPCSetBufferLo((u8 *)ptr + 0x1540);
        firstFl = 0;
    }

    hId = iosCreateHeap(ptr, 0x1540);
    if (hId < 0) {
        rv = -22;
    }

out:
    return rv;
}

static s32 _isfsFuncCb(s32 result, void *arg) {
    ISFSCmd *cmd = (ISFSCmd *)arg;

    if (result >= 0) {
        switch (cmd->func) {
            case 1:
                if (result == 0) {
                    memcpy(cmd->arg0, cmd, 0x1C);
                }
                break;
            case 2:
                if (result == 0) {
                    u8 *p = (u8 *)ROUNDUP32((u8 *)cmd + 0x20);
                    u32 *numPtr = (u32 *)ROUNDUP32(p + 0x40);
                    *(u32 *)cmd->arg0 = *numPtr;
                }
                break;
            case 3:
                if (result == 0) {
                    FSAttr *a = (FSAttr *)ROUNDUP32((u8 *)cmd + 0x40);
                    *(u32 *)cmd->arg0 = a->ownerId;
                    *(u16 *)cmd->arg1 = a->groupId;
                    *(u32 *)cmd->arg2 = a->attr;
                    *(u32 *)cmd->arg3 = a->ownerPerm;
                    *(u32 *)cmd->arg4 = a->groupPerm;
                    *(u32 *)cmd->arg5 = a->otherPerm;
                }
                break;
            case 4:
                if (result == 0) {
                    u8 *p = (u8 *)ROUNDUP32((u8 *)cmd + 0x20);
                    u32 *blocks = (u32 *)ROUNDUP32(p + 0x40);
                    *(u32 *)cmd->arg0 = *blocks;
                    *(u32 *)cmd->arg1 = *(u32 *)ROUNDUP32((u8 *)blocks + 4);
                }
                break;
        }
    }

    __isfsBusy = 0;
    if (cmd->cb != NULL) {
        cmd->cb(result, cmd->cbArg);
    }
    if (cmd != NULL) {
        iosFree(hId, cmd);
    }
    return result;
}

s32 ISFS_CreateDir(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm) {
    ISFSCmd *cmd = NULL;
    s32 rv;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    memcpy(cmd->u.attr.path, path, len + 1);
    cmd->u.attr.attr = (u8)attr;
    cmd->u.attr.ownerPerm = (u8)ownerPerm;
    cmd->u.attr.groupPerm = (u8)groupPerm;
    cmd->u.attr.otherPerm = (u8)otherPerm;

    rv = IOS_Ioctl(__fsFd, 3, &cmd->u.attr, sizeof(FSAttr), NULL, 0);

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_CreateDirAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    memcpy(cmd->u.attr.path, path, len + 1);
    cmd->u.attr.attr = (u8)attr;
    cmd->u.attr.ownerPerm = (u8)ownerPerm;
    cmd->u.attr.groupPerm = (u8)groupPerm;
    cmd->u.attr.otherPerm = (u8)otherPerm;

    return IOS_IoctlAsync(__fsFd, 3, &cmd->u.attr, sizeof(FSAttr), NULL, 0, _isfsFuncCb, cmd);
}

s32 ISFS_ReadDir(const char *path, char *nameList, u32 *num) {
    s32 rv;
    ISFSCmd *cmd = NULL;
    u32 len;
    u8 *p;
    u32 *numPtr;
    u32 inCnt, outCnt;

    if (path == NULL || num == NULL || __fsFd < 0 || ((u32)nameList & 31) != 0 || (len = strnlen(path, 64)) == 64) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    p = (u8 *)ROUNDUP32((u8 *)cmd + 0x20);
    memcpy(p, path, len + 1);
    cmd->u.ioVec[0].base = p;
    cmd->u.ioVec[0].length = 64;

    numPtr = (u32 *)ROUNDUP32(p + 64);
    cmd->u.ioVec[1].base = numPtr;
    cmd->u.ioVec[1].length = 4;

    if (nameList != NULL) {
        *numPtr = *num;
        cmd->u.ioVec[2].base = nameList;
        cmd->u.ioVec[2].length = *num * 13;
        cmd->u.ioVec[3].base = numPtr;
        cmd->u.ioVec[3].length = 4;
        inCnt = 2;
        outCnt = 2;
    } else {
        inCnt = 1;
        outCnt = 1;
    }

    rv = IOS_Ioctlv(__fsFd, 4, inCnt, outCnt, cmd->u.ioVec);
    if (rv == 0) {
        *num = *numPtr;
    }

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_ReadDirAsync(const char *path, char *nameList, u32 *num, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;
    u8 *p;
    u32 *numPtr;
    u32 inCnt, outCnt;

    if (path == NULL || num == NULL || __fsFd < 0 || ((u32)nameList & 31) != 0 || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 2;
    cmd->arg0 = num;

    p = (u8 *)ROUNDUP32((u8 *)cmd + 0x20);
    memcpy(p, path, len + 1);
    cmd->u.ioVec[0].base = p;
    cmd->u.ioVec[0].length = 64;

    numPtr = (u32 *)ROUNDUP32(p + 64);
    cmd->u.ioVec[1].base = numPtr;
    cmd->u.ioVec[1].length = 4;

    if (nameList != NULL) {
        *numPtr = *num;
        cmd->u.ioVec[2].base = nameList;
        cmd->u.ioVec[2].length = *num * 13;
        cmd->u.ioVec[3].base = numPtr;
        cmd->u.ioVec[3].length = 4;
        inCnt = 2;
        outCnt = 2;
    } else {
        inCnt = 1;
        outCnt = 1;
    }

    return IOS_IoctlvAsync(__fsFd, 4, inCnt, outCnt, cmd->u.ioVec, _isfsFuncCb, cmd);
}

s32 ISFS_GetAttr(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm) {
    s32 rv;
    ISFSCmd *cmd = NULL;
    u32 len;
    FSAttr *a;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64 ||
        ownerId == NULL || groupId == NULL || attr == NULL ||
        ownerPerm == NULL || groupPerm == NULL || otherPerm == NULL) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    memcpy(cmd, path, len + 1);
    a = (FSAttr *)ROUNDUP32((u8 *)cmd + 64);
    rv = IOS_Ioctl(__fsFd, 6, cmd, 64, a, sizeof(FSAttr));
    if (rv == 0) {
        *ownerId = a->ownerId;
        *groupId = a->groupId;
        *attr = a->attr;
        *ownerPerm = a->ownerPerm;
        *groupPerm = a->groupPerm;
        *otherPerm = a->otherPerm;
    }

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_GetAttrAsync(const char *path, u32 *ownerId, u16 *groupId, u32 *attr, u32 *ownerPerm, u32 *groupPerm, u32 *otherPerm, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;
    FSAttr *a;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64 ||
        ownerId == NULL || groupId == NULL || attr == NULL ||
        ownerPerm == NULL || groupPerm == NULL || otherPerm == NULL) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->arg0 = ownerId;
    cmd->arg1 = groupId;
    cmd->arg2 = attr;
    cmd->arg3 = ownerPerm;
    cmd->arg4 = groupPerm;
    cmd->arg5 = otherPerm;
    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 3;

    memcpy(cmd, path, len + 1);
    a = (FSAttr *)ROUNDUP32((u8 *)cmd + 64);
    return IOS_IoctlAsync(__fsFd, 6, cmd, 64, a, sizeof(FSAttr), _isfsFuncCb, cmd);
}

s32 ISFS_Delete(const char *path) {
    s32 rv;
    ISFSCmd *cmd = NULL;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    memcpy(cmd, path, len + 1);
    rv = IOS_Ioctl(__fsFd, 7, cmd, 64, NULL, 0);

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_DeleteAsync(const char *path, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    memcpy(cmd, path, len + 1);
    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_IoctlAsync(__fsFd, 7, cmd, 64, NULL, 0, _isfsFuncCb, cmd);
}

s32 ISFS_RenameAsync(const char *oldPath, const char *newPath, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 oldLen;
    u32 newLen;

    if (oldPath == NULL || newPath == NULL || __fsFd < 0 ||
        (oldLen = strnlen(oldPath, 64)) == 64 || (newLen = strnlen(newPath, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    memcpy(cmd->u.rename.oldPath, oldPath, oldLen + 1);
    memcpy(cmd->u.rename.newPath, newPath, newLen + 1);

    return IOS_IoctlAsync(__fsFd, 8, &cmd->u.rename, sizeof(FSRename), NULL, 0, _isfsFuncCb, cmd);
}

s32 ISFS_GetUsageAsync(const char *path, u32 *blocks, u32 *inodes, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;
    u8 *p;
    u32 *blkPtr;
    u32 *inoPtr;

    if (path == NULL || __fsFd < 0 || blocks == NULL || inodes == NULL || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 4;
    cmd->arg0 = blocks;
    cmd->arg1 = inodes;

    p = (u8 *)ROUNDUP32((u8 *)cmd + 0x18);
    memcpy(p, path, len + 1);
    cmd->u.ioVec[0].base = p;
    cmd->u.ioVec[0].length = 64;

    blkPtr = (u32 *)ROUNDUP32(p + 64);
    cmd->u.ioVec[1].base = blkPtr;
    cmd->u.ioVec[1].length = 4;

    inoPtr = (u32 *)ROUNDUP32((u8 *)blkPtr + 4);
    cmd->u.ioVec[2].base = inoPtr;
    cmd->u.ioVec[2].length = 4;

    return IOS_IoctlvAsync(__fsFd, 12, 1, 2, cmd->u.ioVec, _isfsFuncCb, cmd);
}

s32 ISFS_CreateFile(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm) {
    s32 rv;
    ISFSCmd *cmd = NULL;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    memcpy(cmd->u.attr.path, path, len + 1);
    cmd->u.attr.attr = (u8)attr;
    cmd->u.attr.ownerPerm = (u8)ownerPerm;
    cmd->u.attr.groupPerm = (u8)groupPerm;
    cmd->u.attr.otherPerm = (u8)otherPerm;

    rv = IOS_Ioctl(__fsFd, 9, &cmd->u.attr, sizeof(FSAttr), NULL, 0);

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_CreateFileAsync(const char *path, u32 attr, u32 ownerPerm, u32 groupPerm, u32 otherPerm, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;

    if (path == NULL || __fsFd < 0 || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    memcpy(cmd->u.attr.path, path, len + 1);
    cmd->u.attr.attr = (u8)attr;
    cmd->u.attr.ownerPerm = (u8)ownerPerm;
    cmd->u.attr.groupPerm = (u8)groupPerm;
    cmd->u.attr.otherPerm = (u8)otherPerm;

    return IOS_IoctlAsync(__fsFd, 9, &cmd->u.attr, sizeof(FSAttr), NULL, 0, _isfsFuncCb, cmd);
}

s32 ISFS_Open(const char *path, u32 mode) {
    s32 rv;
    ISFSCmd *cmd = NULL;
    u32 len;

    if (path == NULL || (len = strnlen(path, 64)) == 64) {
        rv = -101;
        goto out;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        rv = -22;
        goto out;
    }

    memcpy(cmd, path, len + 1);
    rv = IOS_Open((const char *)cmd, mode);

out:
    if (cmd != NULL) {
        freeCmd(cmd);
    }
    return rv;
}

s32 ISFS_OpenAsync(const char *path, u32 mode, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    u32 len;

    if (path == NULL || (len = strnlen(path, 64)) == 64) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    memcpy(cmd, path, len + 1);
    return IOS_OpenAsync((const char *)cmd, mode, _isfsFuncCb, cmd);
}

s32 ISFS_SeekAsync(s32 fd, s32 offset, s32 whence, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_SeekAsync(fd, offset, whence, _isfsFuncCb, cmd);
}

s32 ISFS_Read(s32 fd, void *buf, u32 len) {
    if (buf == NULL || ((u32)buf & 31) != 0) {
        return -101;
    }
    return IOS_Read(fd, buf, len);
}

s32 ISFS_ReadAsync(s32 fd, void *buf, u32 len, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    if (buf == NULL || ((u32)buf & 31) != 0) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_ReadAsync(fd, buf, len, _isfsFuncCb, cmd);
}

s32 ISFS_Write(s32 fd, const void *buf, u32 len) {
    if (buf == NULL || ((u32)buf & 31) != 0) {
        return -101;
    }
    return IOS_Write(fd, buf, len);
}

s32 ISFS_WriteAsync(s32 fd, const void *buf, u32 len, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd;
    if (buf == NULL || ((u32)buf & 31) != 0) {
        return -101;
    }

    cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_WriteAsync(fd, buf, len, _isfsFuncCb, cmd);
}

s32 ISFS_Close(s32 fd) {
    return IOS_Close(fd);
}

s32 ISFS_CloseAsync(s32 fd, ISFSCallback cb, void *arg) {
    ISFSCmd *cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (cmd == NULL) {
        return -118;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_CloseAsync(fd, _isfsFuncCb, cmd);
}

s32 ISFS_ShutdownAsync(ISFSCallback cb, void *arg) {
    ISFSCmd *cmd = (ISFSCmd *)iosAllocAligned(hId, sizeof(ISFSCmd), 32);
    if (__fsFd < 0) {
        return -101;
    }

    cmd->cb = cb;
    cmd->cbArg = arg;
    cmd->func = 0;

    return IOS_IoctlAsync(__fsFd, 13, NULL, 0, NULL, 0, _isfsFuncCb, cmd);
}
