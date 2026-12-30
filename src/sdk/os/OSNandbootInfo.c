#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct OSNandbootInfo {
    u32 checkSum;
    u32 argValue;
    u8 reserved[0x1018];
} OSNandbootInfo;

typedef struct NANDFileInfo {
    u8 data[0x8C];
} NANDFileInfo;

extern void *memset(void *dst, int c, u32 n);
extern s32 NANDPrivateOpen(const char *path, NANDFileInfo *info, u8 accType);
extern s32 NANDWrite(NANDFileInfo *info, const void *buf, u32 len);
extern s32 NANDRead(NANDFileInfo *info, void *buf, u32 len);
extern s32 NANDClose(NANDFileInfo *info);

static u32 CheckSum(const OSNandbootInfo *info);
BOOL __OSWriteNandbootInfo(OSNandbootInfo *info);
BOOL __OSReadNandbootInfo(OSNandbootInfo *info);

static u32 CheckSum(const OSNandbootInfo *info) {
    u32 *ptr;
    u32 i;
    u32 sum = 0;

    ptr = (u32 *)&info->argValue;
    for (i = 0; i < (sizeof(OSNandbootInfo) - sizeof(u32)) / sizeof(u32); i++) {
        sum += *ptr++;
    }
    return sum;
}

BOOL __OSWriteNandbootInfo(OSNandbootInfo *info) {
    NANDFileInfo file;

    info->checkSum = CheckSum(info);
    if (NANDPrivateOpen("/shared2/sys/NANDBOOTINFO", &file, 2) == 0) {
        if (NANDWrite(&file, info, sizeof(OSNandbootInfo)) != sizeof(OSNandbootInfo)) {
            NANDClose(&file);
            return FALSE;
        }
        return NANDClose(&file) == 0;
    }
    return FALSE;
}

BOOL __OSReadNandbootInfo(OSNandbootInfo *info) {
    NANDFileInfo file;
    s32 ret;

    if (NANDPrivateOpen("/shared2/sys/NANDBOOTINFO", &file, 1) == 0) {
        ret = NANDRead(&file, info, sizeof(OSNandbootInfo));
        NANDClose(&file);
        if (ret != sizeof(OSNandbootInfo)) {
            memset(info, 0, sizeof(OSNandbootInfo));
            return FALSE;
        }
    } else {
        memset(info, 0, sizeof(OSNandbootInfo));
        return FALSE;
    }

    if (CheckSum(info) != info->checkSum) {
        memset(info, 0, sizeof(OSNandbootInfo));
        return FALSE;
    }

    return TRUE;
}
