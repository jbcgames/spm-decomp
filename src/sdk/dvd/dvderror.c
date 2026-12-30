#include <common.h>

typedef struct NANDFileInfo {
    u8 data[0x8C];
} NANDFileInfo;

typedef struct NANDCommandBlock {
    u8 data[0xB8];
} NANDCommandBlock;

typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);
typedef void (*DVDErrorCallback)(s32 result, void *arg);

typedef struct DVDErrorInfo {
    char gameName[4];
    u8 diskNumber;
    u8 gameVersion;
    u8 reserved0[2];
    u32 error;
    u32 dateTime;
    u32 status;
    u32 reserved1;
    u32 nextOffset;
    u32 lastOffset;
    u8 pad[0x80 - 0x20];
} DVDErrorInfo;

extern s64 OSGetTime(void);
extern s32 NANDPrivateCreateDirAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDPrivateCreateAsync(const char *path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDPrivateOpenAsync(const char *path, NANDFileInfo *info, u8 accType, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDWriteAsync(NANDFileInfo *info, const void *buf, u32 len, NANDCallback cb, NANDCommandBlock *block);
extern s32 NANDCloseAsync(NANDFileInfo *info, NANDCallback cb, NANDCommandBlock *block);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)

static NANDFileInfo NandInfo __attribute__((aligned(32)));
static NANDCommandBlock NandCb __attribute__((aligned(16)));
DVDErrorInfo __ErrorInfo __attribute__((aligned(32)));
static DVDErrorCallback Callback;

void cbForNandClose(s32 result, NANDCommandBlock *block);
void cbForNandWrite(s32 result, NANDCommandBlock *block);
void cbForNandSeek(s32 result, NANDCommandBlock *block);
void cbForNandCreate(s32 result, NANDCommandBlock *block);
void cbForNandCreateDir(s32 result, NANDCommandBlock *block);
void __DVDStoreErrorCode(u32 error, DVDErrorCallback callback);

void cbForNandClose(s32 result, NANDCommandBlock *block) {
    (void)block;
    if (Callback != NULL) {
        Callback(result == 0 ? 1 : 2, NULL);
    }
}

void cbForNandWrite(s32 result, NANDCommandBlock *block) {
    (void)result;
    (void)block;
    if (NANDCloseAsync(&NandInfo, cbForNandClose, &NandCb) != 0) {
        if (Callback != NULL) {
            Callback(2, NULL);
        }
    }
}

void cbForNandSeek(s32 result, NANDCommandBlock *block) {
    (void)block;
    if (result == 0) {
        if (NANDWriteAsync(&NandInfo, &__ErrorInfo, sizeof(DVDErrorInfo), cbForNandWrite, &NandCb) != 0) {
            if (NANDCloseAsync(&NandInfo, cbForNandClose, &NandCb) != 0) {
                if (Callback != NULL) {
                    Callback(2, NULL);
                }
            }
        }
    } else {
        if (Callback != NULL) {
            Callback(2, NULL);
        }
    }
}

void cbForNandCreate(s32 result, NANDCommandBlock *block) {
    (void)block;
    if (result == 0 || result == -6) {
        if (NANDPrivateOpenAsync("/shared2/test2/dvderror.dat", &NandInfo, 2, cbForNandSeek, &NandCb) != 0) {
            if (Callback != NULL) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback != NULL) {
            Callback(2, NULL);
        }
    }
}

void cbForNandCreateDir(s32 result, NANDCommandBlock *block) {
    (void)block;
    if (result == 0 || result == -6) {
        if (NANDPrivateCreateAsync("/shared2/test2/dvderror.dat", 0x3F, 0, cbForNandCreate, &NandCb) != 0) {
            if (Callback != NULL) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback != NULL) {
            Callback(2, NULL);
        }
    }
}

void __DVDStoreErrorCode(u32 error, DVDErrorCallback callback) {
    __ErrorInfo.error = error;
    __ErrorInfo.dateTime = (u32)(OSGetTime() / (OS_BUS_CLOCK / 4));
    Callback = callback;
    if (NANDPrivateCreateDirAsync("/shared2/test2", 0x3F, 0, cbForNandCreateDir, &NandCb) != 0) {
        if (Callback != NULL) {
            Callback(2, NULL);
        }
    }
}
