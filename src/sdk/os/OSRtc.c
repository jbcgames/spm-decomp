#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef void (*EXICallback)(s32 chan, void *context);

typedef struct OSSram {
    u16 checkSum;
    u16 checkSumInv;
    u32 ead0;
    u32 ead1;
    u32 counterBias;
    s8 displayOffsetH;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
    u8 dvdErrorCode;
    u8 _padding0;
    u8 flashIDCheckSum[2];
    u16 gbs;
    u8 _padding1[2];
} OSSramEx;

typedef struct SramControlBlock {
    u8 sram[64];
    u32 offset;
    BOOL enabled;
    BOOL locked;
    BOOL sync;
    void (*callback)(void);
} SramControlBlock;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
extern BOOL EXIImmEx(s32 chan, void *buf, s32 len, u32 mode);
extern BOOL EXIDma(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
extern BOOL EXISync(s32 chan);

static SramControlBlock Scb __attribute__((aligned(32)));

void WriteSramCallback(s32 chan, void *context);
void __OSInitSram(void);
static BOOL UnlockSram(BOOL commit, u32 offset);
BOOL __OSSyncSram(void);
BOOL __OSReadROM(void *buffer, s32 length, s32 offset);
u16 OSGetWirelessID(s32 chan);
u16 OSGetGbsMode(void);
void OSSetGbsMode(u16 mode);
void OSSetWirelessID(s32 chan, u16 id);
BOOL __OSGetRTCFlags(u32 *flags);
BOOL __OSClearRTCFlags(void);

static BOOL ReadSram(void *buffer) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, 64);

    if (!EXILock(0, 1, NULL)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0x20000100;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIDma(0, buffer, 64, 0, NULL);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}

static BOOL WriteSram(void *buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;

    if (!EXILock(0, 1, WriteSramCallback)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0xA0000000 | ((offset << 6) + 0x100);
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIImmEx(0, buffer, (s32)size, 1);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}

void WriteSramCallback(s32 chan, void *context) {
    (void)chan;
    (void)context;
    Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, 64 - Scb.offset);
    if (Scb.sync) {
        Scb.offset = 64;
    }
}

static void *LockSram(u32 offset) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (Scb.locked) {
        OSRestoreInterrupts(enabled);
        return NULL;
    }
    Scb.enabled = enabled;
    Scb.locked = TRUE;
    return Scb.sram + offset;
}

void __OSInitSram(void) {
    Scb.locked = Scb.enabled = FALSE;
    Scb.sync = ReadSram(Scb.sram);
    Scb.offset = 64;
    OSSetGbsMode(OSGetGbsMode());
}

static BOOL UnlockSram(BOOL commit, u32 offset) {
    u16 *p;

    if (commit) {
        if (offset == 0) {
            OSSram *sram = (OSSram *)Scb.sram;

            if (((u32)sram->flags & 3) > 2) {
                sram->flags &= ~3;
            }

            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16 *)&sram->counterBias; p < (u16 *)(Scb.sram + sizeof(OSSram)); p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~*p;
            }
        }
        if (offset < Scb.offset) {
            Scb.offset = offset;
        }
        if (Scb.offset <= 20) {
            OSSramEx *sram = (OSSramEx *)(Scb.sram + sizeof(OSSram));

            if (((u32)sram->gbs & 0x7C00) == 0x5000 || ((u32)sram->gbs & 0xC0) == 0xC0) {
                sram->gbs = 0;
            }
        }
        Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, 64 - Scb.offset);
        if (Scb.sync) {
            Scb.offset = 64;
        }
    }
    Scb.locked = FALSE;
    OSRestoreInterrupts(Scb.enabled);
    return Scb.sync;
}

BOOL __OSSyncSram(void) {
    return Scb.sync;
}

BOOL __OSReadROM(void *buffer, s32 length, s32 offset) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, (u32)length);

    if (!EXILock(0, 1, NULL)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = (u32)(offset << 6);
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIDma(0, buffer, length, 0, NULL);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}

u16 OSGetWirelessID(s32 chan) {
    OSSramEx *sram;
    u16 id;

    sram = (OSSramEx *)LockSram(sizeof(OSSram));
    id = sram->wirelessPadID[chan];
    UnlockSram(FALSE, sizeof(OSSram));
    return id;
}

void OSSetWirelessID(s32 chan, u16 id) {
    OSSramEx *sram;

    sram = (OSSramEx *)LockSram(sizeof(OSSram));
    if (sram->wirelessPadID[chan] != id) {
        sram->wirelessPadID[chan] = id;
        UnlockSram(TRUE, sizeof(OSSram));
        return;
    }
    UnlockSram(FALSE, sizeof(OSSram));
}

u16 OSGetGbsMode(void) {
    OSSramEx *sram;
    u16 id;

    sram = (OSSramEx *)LockSram(sizeof(OSSram));
    id = sram->gbs;
    UnlockSram(FALSE, sizeof(OSSram));
    return id;
}

void OSSetGbsMode(u16 mode) {
    OSSramEx *sram;

    if (((u32)mode & 0x7C00) == 0x5000 || ((u32)mode & 0xC0) == 0xC0) {
        mode = 0;
    }

    sram = (OSSramEx *)LockSram(sizeof(OSSram));
    if (mode == sram->gbs) {
        UnlockSram(FALSE, sizeof(OSSram));
        return;
    }
    sram->gbs = mode;
    UnlockSram(TRUE, sizeof(OSSram));
}

BOOL __OSGetRTCFlags(u32 *flags) {
    BOOL err;
    u32 cmd;

    if (!EXILock(0, 1, NULL)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0x21000800;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIImm(0, &cmd, 4, 0, NULL);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    *flags = cmd;
    return !err;
}

BOOL __OSClearRTCFlags(void) {
    BOOL err;
    u32 cmd;
    u32 data = 0;

    if (!EXILock(0, 1, NULL)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0xA1000800;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIImm(0, &data, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}
