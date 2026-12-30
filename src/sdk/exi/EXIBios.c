#pragma scheduling off
#include <common.h>
extern void *memmove(void *dst, const void *src, u32 n);
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef void (*EXICallback)(s32 chan, void *context);
typedef void (*OSInterruptHandler)(s16 interrupt, void *context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    s32 items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

#define EXI_STATE_DMA      0x01
#define EXI_STATE_IMM      0x02
#define EXI_STATE_BUSY     (EXI_STATE_DMA | EXI_STATE_IMM)
#define EXI_STATE_SELECTED 0x04
#define EXI_STATE_ATTACHED 0x08
#define EXI_STATE_LOCKED   0x10

#define EXI_REG_MAX 5
#define EXI_CPR_EXIINT     0x00000002
#define EXI_CPR_TCINT      0x00000008
#define EXI_CPR_EXTINT     0x00000800
#define EXI_CPR_EXT        0x00001000
#define EXI_CPR_ROMDIS     0x00002000

#define EXI_0CR(tstart, dma, rw, tlen) \
    ((((u32)(tstart)) << 0) | (((u32)(dma)) << 1) | (((u32)(rw)) << 2) | (((u32)(tlen)) << 4))

#define EXI_0CPR(exiintmask, exiint, tcintmask, tcint, clk, cs, extintmask, extint, ext, romdis) \
    ((((u32)(exiintmask)) << 0) | (((u32)(exiint)) << 1) | (((u32)(tcintmask)) << 2) | \
     (((u32)(tcint)) << 3) | (((u32)(clk)) << 4) | (((u32)(cs)) << 7) | \
     (((u32)(extintmask)) << 10) | (((u32)(extint)) << 11) | (((u32)(ext)) << 12) | \
     (((u32)(romdis)) << 13))

#define OS_INTERRUPTMASK_EXI_0_EXI (0x80000000u >> 9)
#define OS_INTERRUPTMASK_EXI_0_TC  (0x80000000u >> 10)
#define OS_INTERRUPTMASK_EXI_0_EXT (0x80000000u >> 11)
#define OS_INTERRUPTMASK_EXI_1_EXI (0x80000000u >> 12)
#define OS_INTERRUPTMASK_EXI_1_TC  (0x80000000u >> 13)
#define OS_INTERRUPTMASK_EXI_1_EXT (0x80000000u >> 14)
#define OS_INTERRUPTMASK_EXI_2_EXI (0x80000000u >> 15)
#define OS_INTERRUPTMASK_EXI_2_TC  (0x80000000u >> 16)
#define OS_INTERRUPTMASK_PI_DEBUG  (0x80000000u >> 25)

#define OS_INTERRUPT_EXI_0_EXI 9
#define OS_INTERRUPT_EXI_0_TC  10
#define OS_INTERRUPT_EXI_0_EXT 11
#define OS_INTERRUPT_EXI_1_EXI 12
#define OS_INTERRUPT_EXI_1_TC  13
#define OS_INTERRUPT_EXI_1_EXT 14
#define OS_INTERRUPT_EXI_2_EXI 15
#define OS_INTERRUPT_EXI_2_TC  16
#define OS_INTERRUPT_PI_DEBUG  25

u32 __OSBusClock : 0x800000F8;
s32 __OSExiProbeStartTime[2] : 0x800030C0;
#define OS_BUS_CLOCK __OSBusClock
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OS_EXI_PROBE_START_TIME __OSExiProbeStartTime

typedef struct OSContext {
    u8 raw[0x2C8];
} OSContext;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, OSInterruptHandler handler);
extern OSInterruptHandler __OSGetInterruptHandler(s16 interrupt);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern s64 OSGetTime(void);
extern u32 OSGetTick(void);
extern u32 OSGetConsoleType(void);
extern u32 __OSGetDIConfig(void);
extern void OSRegisterVersion(const char *id);
extern void __OSEnableBarnacle(s32 chan, u32 dev);
extern s32 __OSInIPL;

volatile u32 __EXIRegs[15] : 0xCD006800;

const char *__EXIVersion = "<< RVL_SDK - EXI \trelease build: Nov 30 2006 03:26:56 (0x4199_60831) >>";

static EXIControl Ecb[3];
static u32 IDSerialPort1;

u32 EXIClearInterrupts(s32 chan, BOOL exi, BOOL tc, BOOL ext);
BOOL EXIProbe(s32 chan);
static BOOL __EXIAttach(s32 chan, EXICallback extCallback);
void EXIProbeReset(void);
static void SetExiInterruptMask(s32 chan, EXIControl *exi);
BOOL EXIImm(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
BOOL EXIImmEx(s32 chan, void *buf, s32 len, u32 mode);
BOOL EXIDma(s32 chan, void *buf, s32 len, u32 type, EXICallback callback);
BOOL EXISync(s32 chan);
EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback);
static BOOL __EXIProbe(s32 chan);
BOOL EXIAttach(s32 chan, EXICallback extCallback);
BOOL EXIDetach(s32 chan);
BOOL EXISelect(s32 chan, u32 dev, u32 freq);
BOOL EXIDeselect(s32 chan);
static void EXIIntrruptHandler(s16 interrupt, OSContext *context);
static void TCIntrruptHandler(s16 interrupt, OSContext *context);
static void EXTIntrruptHandler(s16 interrupt, OSContext *context);
void EXIInit(void);
BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback);
BOOL EXIUnlock(s32 chan);
static void UnlockedHandler(s32 chan, void *context);
s32 EXIGetID(s32 chan, u32 dev, u32 *id);

static void SetExiInterruptMask(s32 chan, EXIControl *exi) {
    EXIControl *exi2;

    exi2 = &Ecb[2];
    switch (chan) {
        case 0:
            if ((exi->exiCallback == 0 && exi2->exiCallback == 0) ||
                (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
            } else {
                __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
            }
            break;
        case 1:
            if (exi->exiCallback == 0 || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
            } else {
                __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
            }
            break;
        case 2:
            if (__OSGetInterruptHandler(OS_INTERRUPT_PI_DEBUG) == 0 ||
                (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
            } else {
                __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
            }
            break;
    }
}

static void CompleteTransfer(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    s32 len;
    u8 *buf;
    s32 i;
    u32 data;

    if (exi->state & EXI_STATE_BUSY) {
        if ((exi->state & EXI_STATE_IMM) && (len = exi->immLen) != 0) {
            buf = exi->immBuf;
            data = __EXIRegs[chan * EXI_REG_MAX + 4];
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
            }
        }
        exi->state &= ~EXI_STATE_BUSY;
    }
}

BOOL EXIImm(s32 chan, void *buf, s32 len, u32 type, EXICallback callback) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
        __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_TC >> (3 * chan));
    }

    exi->state |= EXI_STATE_IMM;

    if (type != 0) {
        u32 data;
        s32 i;

        data = 0;
        for (i = 0; i < len; i++) {
            data |= ((u8 *)buf)[i] << ((3 - i) * 8);
        }
        __EXIRegs[chan * EXI_REG_MAX + 4] = data;
    }

    exi->immBuf = buf;
    exi->immLen = (type != 1) ? len : 0;

    __EXIRegs[chan * EXI_REG_MAX + 3] = EXI_0CR(1, 0, type, len - 1);

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXIImmEx(s32 chan, void *buf, s32 len, u32 mode) {
    s32 xLen;

    while (len) {
        xLen = (len < 4) ? len : 4;
        if (!EXIImm(chan, buf, xLen, mode, NULL)) {
            return FALSE;
        }
        if (!EXISync(chan)) {
            return FALSE;
        }
        (u8 *)buf += xLen;
        len -= xLen;
    }
    return TRUE;
}

BOOL EXIDma(s32 chan, void *buf, s32 len, u32 type, EXICallback callback) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
        __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_TC >> (3 * chan));
    }

    exi->state |= EXI_STATE_DMA;

    __EXIRegs[chan * EXI_REG_MAX + 1] = (u32)buf & ~0x1F;
    __EXIRegs[chan * EXI_REG_MAX + 2] = (u32)len;
    __EXIRegs[chan * EXI_REG_MAX + 3] = EXI_0CR(1, 1, type, 0);

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXISync(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    BOOL rc = FALSE;
    BOOL enabled;

    while (exi->state & EXI_STATE_SELECTED) {
        if ((__EXIRegs[chan * EXI_REG_MAX + 3] & 1) == 0) {
            enabled = OSDisableInterrupts();
            if (exi->state & EXI_STATE_SELECTED) {
                CompleteTransfer(chan);
                if (__OSGetDIConfig() != 0xFF ||
                    (OSGetConsoleType() & 0xF0000000) == 0x20000000 ||
                    exi->immLen != 4 ||
                    (__EXIRegs[chan * EXI_REG_MAX] & 0x70) != 0 ||
                    (__EXIRegs[chan * EXI_REG_MAX + 4] != 0x01010000 &&
                     __EXIRegs[chan * EXI_REG_MAX + 4] != 0x05070000 &&
                     __EXIRegs[chan * EXI_REG_MAX + 4] != 0x04220001) ||
                    *(u16 *)0x800030E6 == 0x8200) {
                    rc = TRUE;
                }
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
    return rc;
}

u32 EXIClearInterrupts(s32 chan, BOOL exi, BOOL tc, BOOL ext) {
    u32 cpr;
    u32 prev;

    prev = cpr = __EXIRegs[chan * EXI_REG_MAX];
    cpr &= 0x7F5;
    if (exi) {
        cpr |= 2;
    }
    if (tc) {
        cpr |= 8;
    }
    if (ext) {
        cpr |= 0x800;
    }
    __EXIRegs[chan * EXI_REG_MAX] = cpr;
    return prev;
}

EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback) {
    EXIControl *exi = &Ecb[chan];
    EXICallback prev;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    prev = exi->exiCallback;
    exi->exiCallback = exiCallback;

    if (chan != 2) {
        SetExiInterruptMask(chan, exi);
    } else {
        SetExiInterruptMask(0, &Ecb[0]);
    }

    OSRestoreInterrupts(enabled);
    return prev;
}

static BOOL __EXIProbe(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;
    BOOL rc;
    u32 cpr;
    s32 t;

    if (chan == 2) {
        return TRUE;
    }

    rc = TRUE;
    enabled = OSDisableInterrupts();
    cpr = __EXIRegs[chan * EXI_REG_MAX];
    if (!(exi->state & EXI_STATE_ATTACHED)) {
        if (cpr & EXI_CPR_EXTINT) {
            EXIClearInterrupts(chan, FALSE, FALSE, TRUE);
            exi->idTime = 0;
            OS_EXI_PROBE_START_TIME[chan] = 0;
        }

        if (cpr & EXI_CPR_EXT) {
            t = (s32)(OSGetTime() / (OS_TIMER_CLOCK / 1000) / 100) + 1;
            if (OS_EXI_PROBE_START_TIME[chan] == 0) {
                OS_EXI_PROBE_START_TIME[chan] = t;
            }
            if (t - OS_EXI_PROBE_START_TIME[chan] < 3) {
                rc = FALSE;
            }
        } else {
            exi->idTime = 0;
            OS_EXI_PROBE_START_TIME[chan] = 0;
            rc = FALSE;
        }
    } else if (!(cpr & EXI_CPR_EXT) || (cpr & EXI_CPR_EXTINT)) {
        exi->idTime = 0;
        OS_EXI_PROBE_START_TIME[chan] = 0;
        rc = FALSE;
    }
    OSRestoreInterrupts(enabled);
    return rc;
}

BOOL EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;
    BOOL err;

    EXIProbe(chan);

    enabled = OSDisableInterrupts();
    if (exi->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    err = __EXIAttach(chan, extCallback);
    OSRestoreInterrupts(enabled);
    return err;
}

BOOL EXIProbe(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    BOOL rc;
    u32 id;

    rc = __EXIProbe(chan);
    if (rc && exi->idTime == 0) {
        rc = EXIGetID(chan, 0, &id) ? TRUE : FALSE;
    }
    return rc;
}

static BOOL __EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_ATTACHED) || __EXIProbe(chan) == FALSE) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    EXIClearInterrupts(chan, TRUE, FALSE, FALSE);

    exi->extCallback = extCallback;
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT >> (3 * chan));
    exi->state |= EXI_STATE_ATTACHED;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXIDetach(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return TRUE;
    }
    if ((exi->state & EXI_STATE_LOCKED) && exi->dev == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state &= ~EXI_STATE_ATTACHED;
    __OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_EXT) >> (3 * chan));
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXISelect(s32 chan, u32 dev, u32 freq) {
    EXIControl *exi = &Ecb[chan];
    u32 cpr;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_SELECTED) ||
        (chan != 2 &&
         ((dev == 0 && !(exi->state & EXI_STATE_ATTACHED) && !__EXIProbe(chan)) ||
          !(exi->state & EXI_STATE_LOCKED) || (exi->dev != dev)))) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state |= EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan * EXI_REG_MAX];
    cpr &= 0x405;
    cpr |= EXI_0CPR(0, 0, 0, 0, freq, 1 << dev, 0, 0, 0, 0);
    __EXIRegs[chan * EXI_REG_MAX] = cpr;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
            case 0:
                __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
                break;
            case 1:
                __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
                break;
        }
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXIDeselect(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    u32 cpr;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state &= ~EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan * EXI_REG_MAX];
    __EXIRegs[chan * EXI_REG_MAX] = cpr & 0x405;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
            case 0:
                __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
                break;
            case 1:
                __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
                break;
        }
    }

    OSRestoreInterrupts(enabled);

    if (chan != 2 && (cpr & (1 << 7))) {
        return __EXIProbe(chan) ? TRUE : FALSE;
    }
    return TRUE;
}

static void EXIIntrruptHandler(s16 interrupt, OSContext *context) {
    s32 chan;
    EXIControl *exi;
    EXICallback callback;

    chan = (interrupt - OS_INTERRUPT_EXI_0_EXI) / 3;
    exi = &Ecb[chan];
    EXIClearInterrupts(chan, TRUE, FALSE, FALSE);
    callback = exi->exiCallback;
    if (callback) {
        OSContext exceptionContext;

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);

        callback(chan, context);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

static void TCIntrruptHandler(s16 interrupt, OSContext *context) {
    OSContext exceptionContext;
    s32 chan;
    EXIControl *exi;
    EXICallback callback;

    chan = (interrupt - OS_INTERRUPT_EXI_0_TC) / 3;
    exi = &Ecb[chan];
    __OSMaskInterrupts(0x80000000u >> interrupt);
    EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
    callback = exi->tcCallback;
    if (callback) {
        exi->tcCallback = 0;
        CompleteTransfer(chan);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);

        callback(chan, context);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

static void EXTIntrruptHandler(s16 interrupt, OSContext *context) {
    s32 chan;
    EXIControl *exi;
    EXICallback callback;

    chan = (interrupt - OS_INTERRUPT_EXI_0_EXT) / 3;
    __OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_EXT) >> (3 * chan));
    exi = &Ecb[chan];
    callback = exi->extCallback;
    exi->state &= ~EXI_STATE_ATTACHED;
    if (callback) {
        OSContext exceptionContext;

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);

        exi->extCallback = 0;
        callback(chan, context);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void EXIProbeReset(void) {
    OS_EXI_PROBE_START_TIME[0] = OS_EXI_PROBE_START_TIME[1] = 0;
    Ecb[0].idTime = Ecb[1].idTime = 0;
    __EXIProbe(0);
    __EXIProbe(1);
}

void EXIInit(void) {
    u32 id;

    do {
    } while ((__EXIRegs[3] & 1) == 1 || (__EXIRegs[8] & 1) == 1 || (__EXIRegs[13] & 1) == 1);

    __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_TC |
                       OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_1_EXI |
                       OS_INTERRUPTMASK_EXI_1_TC | OS_INTERRUPTMASK_EXI_1_EXT |
                       OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC);

    __EXIRegs[0] = 0;
    __EXIRegs[5] = 0;
    __EXIRegs[10] = 0;

    __EXIRegs[0] = EXI_CPR_ROMDIS;

    __OSSetInterruptHandler(OS_INTERRUPT_EXI_0_EXI, (OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_0_TC, (OSInterruptHandler)TCIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_0_EXT, (OSInterruptHandler)EXTIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_1_EXI, (OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_1_TC, (OSInterruptHandler)TCIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_1_EXT, (OSInterruptHandler)EXTIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_2_EXI, (OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(OS_INTERRUPT_EXI_2_TC, (OSInterruptHandler)TCIntrruptHandler);

    EXIGetID(0, 2, &IDSerialPort1);

    if (__OSInIPL) {
        EXIProbeReset();
    } else {
        if ((EXIGetID(0, 0, &id) != 0) && (id == 0x07010000)) {
            __OSEnableBarnacle(1, 0);
        } else if ((EXIGetID(1, 0, &id) != 0) && (id == 0x07010000)) {
            __OSEnableBarnacle(0, 2);
        }
    }

    OSRegisterVersion(__EXIVersion);
}

BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    if (exi->state & EXI_STATE_LOCKED) {
        if (unlockedCallback) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].dev == dev) {
                    OSRestoreInterrupts(enabled);
                    return FALSE;
                }
            }
            exi->queue[exi->items].callback = unlockedCallback;
            exi->queue[exi->items].dev = dev;
            exi->items++;
        }
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state |= EXI_STATE_LOCKED;
    exi->dev = dev;
    SetExiInterruptMask(chan, exi);

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXIUnlock(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    BOOL enabled;
    EXICallback unlockedCallback;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_LOCKED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    exi->state &= ~EXI_STATE_LOCKED;
    SetExiInterruptMask(chan, exi);

    if (0 < exi->items) {
        unlockedCallback = exi->queue[0].callback;
        if (0 < --exi->items) {
            memmove(&exi->queue[0], &exi->queue[1], sizeof(exi->queue[0]) * exi->items);
        }
        unlockedCallback(chan, 0);
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

static void UnlockedHandler(s32 chan, void *context) {
    u32 id;
    (void)context;
    EXIGetID(chan, 0, &id);
}

s32 EXIGetID(s32 chan, u32 dev, u32 *id) {
    EXIControl *exi = &Ecb[chan];
    BOOL err;
    u32 cmd;
    s32 startTime;
    BOOL enabled;
    BOOL interrupt;

    if (chan == 0 && dev == 2 && IDSerialPort1 != 0) {
        *id = IDSerialPort1;
        return 1;
    }

    if (chan < 2 && dev == 0) {
        if (!__EXIProbe(chan)) {
            return 0;
        }

        if (exi->idTime == OS_EXI_PROBE_START_TIME[chan]) {
            *id = exi->id;
            return exi->idTime;
        }

        if (!__EXIAttach(chan, NULL)) {
            return 0;
        }
        startTime = OS_EXI_PROBE_START_TIME[chan];
    }

    interrupt = OSDisableInterrupts();
    err = !EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler : NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0;
            err |= !EXIImm(chan, &cmd, 2, 1, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    OSRestoreInterrupts(interrupt);

    if (chan < 2 && dev == 0) {
        EXIDetach(chan);
        enabled = OSDisableInterrupts();
        err |= (startTime != OS_EXI_PROBE_START_TIME[chan]);
        if (!err) {
            exi->id = *id;
            exi->idTime = startTime;
        }
        OSRestoreInterrupts(enabled);

        return err ? 0 : exi->idTime;
    }

    return err ? 0 : !0;
}
