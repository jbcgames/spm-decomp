#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct OSStateFlags {
    u32 checkSum;
    u8 lastBootApp;
    u8 lastShutdown;
    u8 lastDiscState;
    u8 menuMode;
    u8 reserved[24];
} OSStateFlags;

typedef struct NANDFileInfo {
    u8 data[0x8C];
} NANDFileInfo;

extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, int c, u32 n);
extern s32 NANDOpen(const char *path, NANDFileInfo *info, u8 accType);
extern s32 NANDWrite(NANDFileInfo *info, const void *buf, u32 len);
extern s32 NANDRead(NANDFileInfo *info, void *buf, u32 len);
extern s32 NANDClose(NANDFileInfo *info);
extern s32 NANDDelete(const char *path);

static OSStateFlags StateFlags __attribute__((aligned(32)));

static u32 CheckSum(const OSStateFlags *flags);
BOOL __OSWriteStateFlags(const OSStateFlags *flags);
BOOL __OSReadStateFlags(OSStateFlags *flags);

static u32 CheckSum(const OSStateFlags *flags) {
    u32 *ptr;
    u32 i;
    u32 sum = 0;

    ptr = (u32 *)&flags->lastBootApp;
    for (i = 0; i < (sizeof(OSStateFlags) - sizeof(u32)) / sizeof(u32); i++) {
        sum += *ptr++;
    }
    return sum;
}

BOOL __OSWriteStateFlags(const OSStateFlags *flags) {
    NANDFileInfo file;

    memcpy(&StateFlags, flags, sizeof(OSStateFlags));
    StateFlags.checkSum = CheckSum(&StateFlags);

    if (NANDOpen("/title/00000001/00000002/data/state.dat", &file, 2) == 0) {
        if (NANDWrite(&file, &StateFlags, sizeof(OSStateFlags)) != sizeof(OSStateFlags)) {
            NANDClose(&file);
            return FALSE;
        }
        if (NANDClose(&file) != 0) {
            return FALSE;
        }
    } else {
        return FALSE;
    }

    return TRUE;
}

BOOL __OSReadStateFlags(OSStateFlags *flags) {
    NANDFileInfo file;
    s32 ret;

    if (NANDOpen("/title/00000001/00000002/data/state.dat", &file, 1) == 0) {
        ret = NANDRead(&file, &StateFlags, sizeof(OSStateFlags));
        NANDClose(&file);
        if (ret != sizeof(OSStateFlags)) {
            NANDDelete("/title/00000001/00000002/data/state.dat");
            memset(flags, 0, sizeof(OSStateFlags));
            return FALSE;
        }
    } else {
        memset(flags, 0, sizeof(OSStateFlags));
        return FALSE;
    }

    if (CheckSum(&StateFlags) != StateFlags.checkSum) {
        memset(flags, 0, sizeof(OSStateFlags));
        return FALSE;
    }

    memcpy(flags, &StateFlags, sizeof(OSStateFlags));
    return TRUE;
}
