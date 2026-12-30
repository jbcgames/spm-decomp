#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define PAD_CHAN0_BIT 0x80000000

typedef struct PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerL;
    u8 triggerR;
    u8 analogA;
    u8 analogB;
    s8 err;
} PADStatus;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

typedef BOOL (*OSShutdownFunction)(BOOL pass, u32 event);
typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

typedef void (*SICallback)(s32 chan, u32 sr, OSContext *context);
typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);
typedef void (*PADSamplingCallback)(void);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSRegisterVersion(const char *id);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
extern s64 OSGetTime(void);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void *memset(void *dst, int c, u32 n);
extern void *memcpy(void *dst, const void *src, u32 n);
extern u32 SIGetType(s32 chan);
extern u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback callback);
extern BOOL SIGetResponse(s32 chan, void *data);
extern void SISetCommand(s32 chan, u32 command);
extern u32 SIEnablePolling(u32 poll);
extern u32 SIDisablePolling(u32 poll);
extern BOOL SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes, SICallback callback, s64 delay);
extern BOOL SIBusy(void);
extern void SIRefreshSamplingRate(void);
extern void __VIResetSIIdle(void);
extern PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback);

extern u32 __PADSpec;
extern BOOL __OSInIPL;

void UpdateOrigin(s32 chan);
void PADOriginCallback(s32 chan, u32 error, OSContext *context);
void PADProbeCallback(s32 chan, u32 error, OSContext *context);
void PADTypeAndStatusCallback(s32 chan, u32 type);
BOOL PADReset(u32 mask);
BOOL PADRecalibrate(u32 mask);
BOOL PADInit(void);
#pragma dont_inline off
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
#pragma dont_inline on
BOOL OnReset(BOOL final, u32 event);
#pragma dont_inline off
void SamplingHandler(s16 interrupt, OSContext *context);
BOOL __PADDisableRecalibration(BOOL disable);

static const char *__PADVersion = "<< RVL_SDK - PAD \trelease build: Nov 30 2006 03:31:43 (0x4199_60831) >>";

static PADStatus Origin[4];
static u32 Type[4];
static u32 CmdProbeDevice[4];
static PADStatus LastStatus[4];

static s32 ResettingChan = 32;
static u32 BarrelBits = 0xF0000000;
static u32 AnalogMode = 0x300;
static u32 Spec = 5;
static void (*MakeStatus)(s32 chan, PADStatus *status, u32 data[2]) = SPEC2_MakeStatus;
static u32 CmdReadOrigin = 0x41000000;
static u32 CmdCalibrate = 0x42000000;

static BOOL Recalibrated;
static PADSamplingCallback SamplingCallback;
static u32 XPatchBits;
static u32 WaitingBits;
static u32 CheckingBits;
static u32 PendingBits;
static u32 RecalibrateBits;
static u32 ResettingBits;
static u32 EnabledBits;
static BOOL Initialized;

static OSShutdownFunctionInfo ResetFunctionInfo = {
    OnReset,
    127,
    NULL,
    NULL,
};

static inline void DoReset(void) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan != 32) {
        chanBit = PAD_CHAN0_BIT >> ResettingChan;
        ResettingBits &= ~chanBit;
        memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
        SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
    }
}

static inline void Enable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, data);
    cmd = (0x40 << 16) | AnalogMode;
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

void UpdateOrigin(s32 chan) {
    PADStatus *origin;
    u32 chanBit = PAD_CHAN0_BIT >> chan;

    origin = &Origin[chan];
    switch (AnalogMode & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        origin->triggerL &= ~15;
        origin->triggerR &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x100:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x200:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerL &= ~15;
        origin->triggerR &= ~15;
        break;
    case 0x300:
        break;
    case 0x400:
        break;
    }

    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;

    if ((BarrelBits & chanBit) && origin->stickX > 64) {
        if ((SIGetType(chan) & 0xFFFF0000) == 0x09000000) {
            origin->stickX = 0;
        }
    }
}

void PADOriginCallback(s32 chan, u32 error, OSContext *context) {
    (void)chan;
    (void)context;
    if (!(error & 0x0F)) {
        UpdateOrigin(ResettingChan);
        Enable(ResettingChan);
    }
    DoReset();
}

void PADProbeCallback(s32 chan, u32 error, OSContext *context) {
    (void)chan;
    (void)context;
    if (!(error & 0x0F)) {
        Enable(ResettingChan);
        WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
    }
    DoReset();
}

void PADTypeAndStatusCallback(s32 chan, u32 type) {
    u32 chanBit;
    u32 recalibrate;
    BOOL rc = TRUE;
    u32 error;

    (void)chan;
    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    error = type & 0xFF;
    recalibrate = RecalibrateBits & chanBit;
    RecalibrateBits &= ~chanBit;

    if (error & 0x0F) {
        DoReset();
        return;
    }

    type &= ~0xFF;
    Type[ResettingChan] = type;

    if ((type & 0x18000000) != 0x08000000 || !(type & 0x01000000)) {
        DoReset();
        return;
    }

    if (Spec < 2) {
        Enable(ResettingChan);
        DoReset();
        return;
    }

    if (!(type & 0x80000000) || (type & 0x04000000)) {
        if (recalibrate) {
            rc = SITransfer(ResettingChan, &CmdCalibrate, 3, &Origin[ResettingChan], 10, PADOriginCallback, 0);
        } else {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback, 0);
        }
    } else if ((type & 0x00100000) && !(type & 0x00080000) && !(type & 0x00040000)) {
        if (type & 0x40000000) {
            rc = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback, 0);
        } else {
            rc = SITransfer(ResettingChan, &CmdProbeDevice[ResettingChan], 3, &Origin[ResettingChan], 8, PADProbeCallback, 0);
        }
    }

    if (!rc) {
        PendingBits |= chanBit;
        DoReset();
    }
}

BOOL PADReset(u32 mask) {
    BOOL enabled;
    u32 diableBits;

    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    diableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    XPatchBits &= ~mask;

    if (Spec == 4) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(diableBits);
    if (ResettingChan == 32) {
        DoReset();
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL PADRecalibrate(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    XPatchBits &= ~mask;

    if (!(*(u8 *)0x800030E3 & 0x40)) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(disableBits);
    if (ResettingChan == 32) {
        DoReset();
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma dont_inline on
BOOL PADInit(void) {
    s32 chan;

    if (Initialized) {
        return TRUE;
    }

    OSRegisterVersion(__PADVersion);
    if (__PADSpec) {
        u32 spec = __PADSpec;
        __PADSpec = 0;
        switch (spec) {
        case 0:
            MakeStatus = SPEC0_MakeStatus;
            break;
        case 1:
            MakeStatus = SPEC1_MakeStatus;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            MakeStatus = SPEC2_MakeStatus;
            break;
        }
        Spec = spec;
    }

    Initialized = TRUE;

    if (__OSInIPL) {
        s64 time = OSGetTime();
        *(u16 *)0x800030E0 = (u16)(((time & 0xFFFF) + ((time >> 16) & 0xFFFF) + ((time >> 32) & 0xFFFF) + ((time >> 48) & 0xFFFF)) & 0x3FFF);
        RecalibrateBits = 0xF0000000;
    }

    {
        u16 wirelessFixMode = *(u16 *)0x800030E0;
        for (chan = 0; chan < 4; chan++) {
            CmdProbeDevice[chan] = 0x4D000000u | ((u32)chan << 22) | (((u32)wirelessFixMode & 0x3FFFu) << 8);
        }
    }

    SIRefreshSamplingRate();
    OSRegisterShutdownFunction(&ResetFunctionInfo);
    return PADReset(0xF0000000);
}

#pragma dont_inline off
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    (void)chan;
    status->button = 0;
    status->button |= ((data[0] >> 19) & 1) ? 0x0100 : 0;
    status->button |= ((data[0] >> 21) & 1) ? 0x0200 : 0;
    status->button |= ((data[0] >> 24) & 1) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 1) ? 0x0800 : 0;
    status->button |= ((data[0] >> 20) & 1) ? 0x1000 : 0;

    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerL = (u8)(data[0] >> 8);
    status->triggerR = (u8)(data[0]);
    status->analogA = 0;
    status->analogB = 0;

    if (status->triggerL >= 170) {
        status->button |= 0x0040;
    }
    if (status->triggerR >= 170) {
        status->button |= 0x0020;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    (void)chan;
    status->button = 0;
    status->button |= ((data[0] >> 23) & 1) ? 0x0100 : 0;
    status->button |= ((data[0] >> 24) & 1) ? 0x0200 : 0;
    status->button |= ((data[0] >> 21) & 1) ? 0x0400 : 0;
    status->button |= ((data[0] >> 20) & 1) ? 0x0800 : 0;
    status->button |= ((data[0] >> 25) & 1) ? 0x1000 : 0;

    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerL = (u8)(data[0] >> 8);
    status->triggerR = (u8)(data[0]);
    status->analogA = 0;
    status->analogB = 0;

    if (status->triggerL >= 170) {
        status->button |= 0x0040;
    }
    if (status->triggerR >= 170) {
        status->button |= 0x0020;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min) {
            var = min;
        }
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var) {
            var = max;
        }
    }
    return (s8)(var - org);
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org) {
        var = org;
    }
    return (u8)(var - org);
}

static inline s32 DiffSq(s32 a, s32 b) {
    s32 d = a * a - b * b;
    return d < 0 ? -d : d;
}

void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    PADStatus *origin;

    status->button = (u16)((data[0] >> 16) & 0x3FFF);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (AnalogMode & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerL = (u8)((data[1] >> 8) & 0xF0);
        status->triggerR = (u8)((data[1] >> 4) & 0xF0);
        status->analogA = (u8)(data[1] & 0xF0);
        status->analogB = (u8)((data[1] << 4) & 0xF0);
        break;
    case 0x100:
        status->substickX = (s8)((data[1] >> 24) & 0xF0);
        status->substickY = (s8)((data[1] >> 20) & 0xF0);
        status->triggerL = (u8)(data[1] >> 16);
        status->triggerR = (u8)(data[1] >> 8);
        status->analogA = (u8)(data[1] & 0xF0);
        status->analogB = (u8)((data[1] << 4) & 0xF0);
        break;
    case 0x200:
        status->substickX = (s8)((data[1] >> 24) & 0xF0);
        status->substickY = (s8)((data[1] >> 20) & 0xF0);
        status->triggerL = (u8)((data[1] >> 16) & 0xF0);
        status->triggerR = (u8)((data[1] >> 12) & 0xF0);
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1]);
        break;
    case 0x300:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerL = (u8)(data[1] >> 8);
        status->triggerR = (u8)(data[1]);
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerL = 0;
        status->triggerR = 0;
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1]);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    if ((Type[chan] & 0xFFFF0000) == 0x09000000 && ((status->button & 0x80) ^ 0x80)) {
        XPatchBits |= PAD_CHAN0_BIT >> chan;
        status->stickX = 0;
        status->stickY = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    }

    XPatchBits &= ~(PAD_CHAN0_BIT >> chan);
    origin = &Origin[chan];

    status->stickX = ClampS8(status->stickX, origin->stickX);
    status->stickY = ClampS8(status->stickY, origin->stickY);
    status->substickX = ClampS8(status->substickX, origin->substickX);
    status->substickY = ClampS8(status->substickY, origin->substickY);
    status->triggerL = ClampU8(status->triggerL, origin->triggerL);
    status->triggerR = ClampU8(status->triggerR, origin->triggerR);

    if (__abs((s32)status->stickX * (s32)status->stickX - (s32)LastStatus[chan].stickX * (s32)LastStatus[chan].stickX) >= 9 ||
        __abs((s32)status->stickY * (s32)status->stickY - (s32)LastStatus[chan].stickY * (s32)LastStatus[chan].stickY) >= 9 ||
        __abs((s32)status->substickX * (s32)status->substickX - (s32)LastStatus[chan].substickX * (s32)LastStatus[chan].substickX) >= 9 ||
        __abs((s32)status->substickY * (s32)status->substickY - (s32)LastStatus[chan].substickY * (s32)LastStatus[chan].substickY) >= 9 ||
        __abs((s32)status->triggerL * (s32)status->triggerL - (s32)LastStatus[chan].triggerL * (s32)LastStatus[chan].triggerL) >= 9 ||
        __abs((s32)status->triggerR * (s32)status->triggerR - (s32)LastStatus[chan].triggerR * (s32)LastStatus[chan].triggerR) >= 9 ||
        status->button != LastStatus[chan].button) {
        __VIResetSIIdle();
    }

    memcpy(&LastStatus[chan], status, sizeof(PADStatus));
}

#pragma dont_inline on
BOOL OnReset(BOOL final, u32 event) {
    BOOL sync;

    (void)event;
    if (SamplingCallback) {
        SamplingCallback = NULL;
        PADSetSamplingCallback((PADSamplingCallback)SamplingHandler);
    }

    if (!final) {
        sync = (ResettingBits == 0 && ResettingChan == 32) && !SIBusy();
        if (!Recalibrated && sync) {
            Recalibrated = PADRecalibrate(0xF0000000);
            return FALSE;
        }
        return sync;
    } else {
        Recalibrated = FALSE;
    }
    return TRUE;
}

#pragma dont_inline off
void SamplingHandler(s16 interrupt, OSContext *context) {
    OSContext exceptionContext;

    (void)interrupt;
    if (SamplingCallback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        SamplingCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (*(u8 *)0x800030E3 & 0x40) ? TRUE : FALSE;
    *(u8 *)0x800030E3 &= ~0x40;
    if (disable) {
        *(u8 *)0x800030E3 |= 0x40;
    }
    OSRestoreInterrupts(enabled);
    return prev;
}
