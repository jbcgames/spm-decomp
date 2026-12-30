#include <common.h>

extern BOOL SCFindU8Item(u8 *val, u32 id);
extern BOOL SCFindS8Item(s8 *val, u32 id);
extern BOOL SCFindU32Item(u32 *val, u32 id);
extern BOOL SCFindByteArrayItem(void *buf, u32 len, u32 id);
extern BOOL SCReplaceU8Item(u8 val, u32 id);
extern BOOL SCReplaceByteArrayItem(const void *buf, u32 len, u32 id);
extern s8 SCGetProductArea(void);

u8 SCGetAspectRatio(void);
s8 SCGetDisplayOffsetH(void);
BOOL SCGetIdleMode(void *mode);
u8 SCGetLanguage(void);
u8 SCGetProgressiveMode(void);
u8 SCGetScreenSaverMode(void);
u8 SCGetSoundMode(void);
u32 SCGetCounterBias(void);
BOOL SCGetBtDeviceInfoArray(void *info);
BOOL SCSetBtDeviceInfoArray(const void *info);
u32 SCGetBtDpdSensibility(void);
u8 SCGetWpadMotorMode(void);
BOOL SCSetWpadMotorMode(u8 mode);
u8 SCGetWpadSensorBarPosition(void);
u8 SCGetWpadSpeakerVolume(void);
BOOL SCSetWpadSpeakerVolume(u8 vol);

u8 SCGetAspectRatio(void) {
    u8 item;
    if (!SCFindU8Item(&item, 1)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

s8 SCGetDisplayOffsetH(void) {
    s8 item;
    if (!SCFindS8Item(&item, 5)) {
        item = 0;
    } else if (item < -32) {
        item = -32;
    } else if (item > 32) {
        item = 32;
    }
    return (s8)(item & ~1);
}

BOOL SCGetIdleMode(void *mode) {
    return SCFindByteArrayItem(mode, 2, 9);
}

u8 SCGetLanguage(void) {
    u8 item;
    if (!SCFindU8Item(&item, 11)) {
        if (SCGetProductArea() == 0) {
            item = 0;
        } else {
            item = 1;
        }
    } else if (item > 9) {
        item = 1;
    }
    return item;
}

u8 SCGetProgressiveMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 14)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetScreenSaverMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 15)) {
        item = 1;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetSoundMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 17)) {
        item = 1;
    } else if (item != 0 && item != 1 && item != 2) {
        item = 1;
    }
    return item;
}

u32 SCGetCounterBias(void) {
    u32 item;
    if (!SCFindU32Item(&item, 0)) {
        item = 0x0B49D800;
    }
    return item;
}

BOOL SCGetBtDeviceInfoArray(void *info) {
    return SCFindByteArrayItem(info, 0x461, 28);
}

BOOL SCSetBtDeviceInfoArray(const void *info) {
    return SCReplaceByteArrayItem(info, 0x461, 28);
}

u32 SCGetBtDpdSensibility(void) {
    u32 item;
    if (!SCFindU32Item(&item, 29)) {
        item = 2;
    } else if (item < 1) {
        item = 1;
    } else if (item > 5) {
        item = 5;
    }
    return item;
}

u8 SCGetWpadMotorMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 31)) {
        item = 1;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

BOOL SCSetWpadMotorMode(u8 mode) {
    return SCReplaceU8Item(mode, 31);
}

u8 SCGetWpadSensorBarPosition(void) {
    u8 item;
    if (!SCFindU8Item(&item, 32)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetWpadSpeakerVolume(void) {
    u8 item;
    if (!SCFindU8Item(&item, 30)) {
        item = 89;
    } else if (item > 127) {
        item = 127;
    }
    return item;
}

BOOL SCSetWpadSpeakerVolume(u8 vol) {
    return SCReplaceU8Item(vol, 30);
}
