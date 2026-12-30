#include <common.h>

typedef struct OSContext OSContext;
typedef struct OSAlarm {
    u8 unk[0x30];
} OSAlarm;

typedef void (*SICallback)(s32 chan, u32 sr, OSContext *context);
typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext *context);
typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    void *input;
    SICallback callback;
} SIControl;

typedef struct SIPacket {
    s32 chan;
    void *output;
    u32 outputBytes;
    void *input;
    u32 inputBytes;
    SICallback callback;
    s64 fire;
} SIPacket;

typedef union SIComCsr {
    u32 val;
    struct {
        u32 tcint : 1;
        u32 tcintmsk : 1;
        u32 comerr : 1;
        u32 rdstint : 1;
        u32 rdstintmsk : 1;
        u32 pad2 : 4;
        u32 outlngth : 7;
        u32 pad1 : 1;
        u32 inlngth : 7;
        u32 pad0 : 5;
        u32 channel : 2;
        u32 tstart : 1;
    } f;
} SIComCsr;

volatile u32 __SIRegs[64] : 0xCD006400;

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSRegisterVersion(const char *id);
extern s64 __OSGetSystemTime(void);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void OSSetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler);
extern void OSCancelAlarm(OSAlarm *alarm);
extern u16 OSGetWirelessID(s32 chan);
extern void OSSetWirelessID(s32 chan, u16 id);
extern u32 VIGetCurrentLine(void);
extern void SISetSamplingRate(u32 msec);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))
#define OSMicrosecondsToTicks(usec) (((usec) * (OS_TIMER_CLOCK / 125000)) / 8)

const char *__SIVersion = "<< RVL_SDK - SI \trelease build: Nov 30 2006 03:31:44 (0x4199_60831) >>";

static SIControl Si = { -1 };
static u32 Type[4] = { 0x8, 0x8, 0x8, 0x8 };

static SIPacket Packet[4];
static s64 XferTime[4];
static s64 TypeTime[4];
static OSAlarm Alarm[4];
static u32 InputBuffer[4][2];
static volatile s32 InputBufferValid[4];
static volatile u32 InputBufferVcount[4];
static __OSInterruptHandler RDSTHandler[4];
static u32 CmdFixDevice[4];
static SITypeAndStatusCallback TypeCallback[4][4];
static u32 Waiting;

s32 SIBusy(void);
s32 SIIsChanBusy(s32 chan);
u32 CompleteTransfer(void);
static void SIInterruptHandler(s16 interrupt, OSContext *context);
s32 SIEnablePollingInterrupt(s32 enable);
s32 PADSetSamplingCallback(__OSInterruptHandler handler);
void SIInit(void);
s32 __SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes, SICallback callback);
void SISetCommand(s32 chan, u32 command);
u32 SISetXY(u32 x, u32 y);
u32 SIEnablePolling(u32 poll);
u32 SIDisablePolling(u32 poll);
s32 SIGetResponse(s32 chan, void *data);
void AlarmHandler(OSAlarm *alarm, OSContext *context);
s32 SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes, SICallback callback, s64 delay);
void __SIFixDeviceRef(void);
static void GetTypeCallback(s32 chan, u32 error, OSContext *context);
u32 SIGetType(s32 chan);
u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback typeCallback);

static u32 __SIGetStatus(s32 chan) {
    s32 enabled;
    u32 sr;

    enabled = OSDisableInterrupts();
    sr = __SIRegs[14];
    sr >>= 8 * (3 - chan);
    if (sr & 0x08) {
        if (!(Type[chan] & 0x80)) {
            Type[chan] = 0x08;
        }
    }
    OSRestoreInterrupts(enabled);
    return sr;
}

static s32 SIGetResponseRaw(s32 chan) {
    u32 sr;

    sr = __SIGetStatus(chan);
    if (sr & 0x20) {
        InputBuffer[chan][0] = __SIRegs[3 * chan + 1];
        InputBuffer[chan][1] = __SIRegs[3 * chan + 2];
        InputBufferValid[chan] = 1;
        return 1;
    }
    return 0;
}

s32 SIBusy(void) {
    return Si.chan != -1 ? 1 : 0;
}

s32 SIIsChanBusy(s32 chan) {
    return (Packet[chan].chan != -1 || Si.chan == chan);
}

u32 CompleteTransfer(void) {
    u32 sr;
    u32 i;
    u32 rLen;
    u8 *input;

    sr = __SIRegs[14];
    __SIRegs[13] = (__SIRegs[13] | 0x80000000) & ~1;

    if (Si.chan != -1) {
        XferTime[Si.chan] = __OSGetSystemTime();
        input = (u8 *)Si.input;
        rLen = Si.inputBytes / 4;
        for (i = 0; i < rLen; i++) {
            *(u32 *)input = __SIRegs[32 + i];
            input += 4;
        }

        rLen = Si.inputBytes & 3;
        if (rLen) {
            u32 temp = __SIRegs[32 + i];
            for (i = 0; i < rLen; i++) {
                *input++ = (u8)(temp >> ((3 - i) * 8));
            }
        }

        if (__SIRegs[13] & 0x20000000) {
            sr >>= 8 * (3 - Si.chan);
            sr &= 0x0F;
            if ((sr & 0x08) && !(Type[Si.chan] & 0x80)) {
                Type[Si.chan] = 0x08;
            }
            if (sr == 0) {
                sr = 0x04;
            }
        } else {
            TypeTime[Si.chan] = __OSGetSystemTime();
            sr = 0;
        }

        Si.chan = -1;
    }
    return sr;
}

static void SITransferNext(s32 chan) {
    s32 i;
    SIPacket *packet;
    s64 now;

    for (i = 0; i < 4; i++) {
        chan++;
        chan %= 4;
        packet = &Packet[chan];
        if (packet->chan != -1) {
            now = __OSGetSystemTime();
            if (packet->fire <= now) {
                if (__SITransfer(packet->chan, packet->output, packet->outputBytes,
                                 packet->input, packet->inputBytes, packet->callback)) {
                    OSCancelAlarm(&Alarm[chan]);
                    packet->chan = -1;
                }
                break;
            }
        }
    }
}

static void SIInterruptHandler(s16 interrupt, OSContext *context) {
    u32 reg;

    reg = __SIRegs[13];
    if ((reg & 0xC0000000) == 0xC0000000) {
        s32 chan;
        u32 sr;
        SICallback callback;
        chan = Si.chan;
        sr = CompleteTransfer();
        callback = Si.callback;
        Si.callback = NULL;

        SITransferNext(chan);

        if (callback) {
            callback(chan, sr, context);
        }

        sr = __SIRegs[14];
        sr &= (0x0F000000 >> (chan * 8));
        __SIRegs[14] = sr;

        if (Type[chan] == 0x80 && !SIIsChanBusy(chan)) {
            static u32 cmdTypeAndStatus = 0;
            SITransfer(chan, &cmdTypeAndStatus, 1, &Type[chan], 3, GetTypeCallback,
                       OSMicrosecondsToTicks(65));
        }
    }

    if ((reg & 0x18000000) == 0x18000000) {
        s32 i;
        u32 vcount;
        u32 x;

        vcount = VIGetCurrentLine() + 1;
        x = (Si.poll & 0x03FF0000) >> 16;

        for (i = 0; i < 4; i++) {
            if (SIGetResponseRaw(i)) {
                InputBufferVcount[i] = vcount;
            }
        }

        for (i = 0; i < 4; i++) {
            if (!(Si.poll & (0x80000000 >> (24 + i)))) {
                continue;
            }
            if (InputBufferVcount[i] == 0 || InputBufferVcount[i] + (x >> 1) < vcount) {
                return;
            }
        }

        for (i = 0; i < 4; i++) {
            InputBufferVcount[i] = 0;
        }

        for (i = 0; i < 4; i++) {
            if (RDSTHandler[i]) {
                RDSTHandler[i](interrupt, context);
            }
        }
    }
}

s32 SIEnablePollingInterrupt(s32 enable) {
    s32 enabled;
    SIComCsr comcsr;
    s32 rc;
    s32 i;

    enabled = OSDisableInterrupts();
    comcsr.val = __SIRegs[13];
    rc = (s32)comcsr.f.rdstintmsk;

    if (enable) {
        comcsr.f.rdstintmsk = 1;
        for (i = 0; i < 4; i++) {
            InputBufferVcount[i] = 0;
        }
    } else {
        comcsr.f.rdstintmsk = 0;
    }

    comcsr.f.tcint = 0;
    comcsr.f.tstart = 0;
    __SIRegs[13] = comcsr.val;
    OSRestoreInterrupts(enabled);
    return rc;
}

#pragma dont_inline on
s32 PADSetSamplingCallback(__OSInterruptHandler handler) {
    s32 enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (RDSTHandler[i] == handler) {
            RDSTHandler[i] = NULL;
            for (i = 0; i < 4; i++) {
                if (RDSTHandler[i]) {
                    break;
                }
            }
            if (i == 4) {
                SIEnablePollingInterrupt(0);
            }
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
#pragma dont_inline off

void SIInit(void) {
    static s32 Initialized;

    if (Initialized) {
        return;
    }

    OSRegisterVersion(__SIVersion);
    Packet[0].chan = Packet[1].chan = Packet[2].chan = Packet[3].chan = -1;
    Si.poll = 0;
    SISetSamplingRate(0);
    while (__SIRegs[13] & 1) {
    }
    __SIRegs[13] = 0x80000000;
    __OSSetInterruptHandler(20, SIInterruptHandler);
    __OSUnmaskInterrupts(0x800);
    SIGetType(0);
    SIGetType(1);
    SIGetType(2);
    SIGetType(3);
    Initialized = 1;
}

s32 __SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes, SICallback callback) {
    s32 enabled;
    SIComCsr comcsr;
    u32 i;

    enabled = OSDisableInterrupts();
    if (Si.chan != -1) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    __SIRegs[14] = __SIRegs[14] & (0x0F000000 >> (chan * 8));

    Si.chan = chan;
    Si.callback = callback;
    Si.inputBytes = inputBytes;
    Si.input = input;

    for (i = 0; i < (outputBytes + 3) / 4; i++) {
        __SIRegs[32 + i] = ((u32 *)output)[i];
    }

    comcsr.val = __SIRegs[13];
    comcsr.f.tcint = 1;
    comcsr.f.tcintmsk = callback ? 1 : 0;
    comcsr.f.outlngth = outputBytes == 128 ? 0 : outputBytes;
    comcsr.f.inlngth = inputBytes == 128 ? 0 : inputBytes;
    comcsr.f.channel = chan;
    comcsr.f.tstart = 1;
    __SIRegs[13] = comcsr.val;

    OSRestoreInterrupts(enabled);
    return 1;
}

void SISetCommand(s32 chan, u32 command) {
    __SIRegs[3 * chan] = command;
}

u32 SISetXY(u32 x, u32 y) {
    s32 enabled;

    x <<= 16;
    y <<= 8;
    x |= y;

    enabled = OSDisableInterrupts();
    Si.poll &= ~0x03FFFF00;
    Si.poll |= x;
    x = Si.poll;
    __SIRegs[12] = x;
    OSRestoreInterrupts(enabled);
    return x;
}

u32 SIEnablePolling(u32 poll) {
    s32 enabled;
    u32 en;

    if (poll == 0) {
        return Si.poll;
    }

    enabled = OSDisableInterrupts();
    poll >>= 24;
    en = (poll >> 4) & 0x0F;
    poll &= (0x03FFFFF0 | en);
    Si.poll &= ~en;
    Si.poll |= poll;
    poll = Si.poll;
    __SIRegs[14] = 0x80000000;
    __SIRegs[12] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

u32 SIDisablePolling(u32 poll) {
    s32 enabled;

    if (poll == 0) {
        return Si.poll;
    }

    enabled = OSDisableInterrupts();
    poll >>= 24;
    poll &= 0xF0;
    poll = Si.poll & ~poll;
    __SIRegs[12] = poll;
    Si.poll = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

s32 SIGetResponse(s32 chan, void *data) {
    s32 rc;
    s32 enabled;

    enabled = OSDisableInterrupts();
    SIGetResponseRaw(chan);
    rc = InputBufferValid[chan];
    InputBufferValid[chan] = 0;
    if (rc) {
        ((u32 *)data)[0] = InputBuffer[chan][0];
        ((u32 *)data)[1] = InputBuffer[chan][1];
    }
    OSRestoreInterrupts(enabled);
    return rc;
}

void AlarmHandler(OSAlarm *alarm, OSContext *context) {
    s32 chan;
    SIPacket *packet;

    (void)context;
    chan = alarm - Alarm;
    packet = &Packet[chan];
    if (packet->chan != -1) {
        if (__SITransfer(packet->chan, packet->output, packet->outputBytes,
                         packet->input, packet->inputBytes, packet->callback)) {
            packet->chan = -1;
        }
    }
}

s32 SITransfer(s32 chan, void *output, u32 outputBytes, void *input, u32 inputBytes, SICallback callback, s64 delay) {
    s32 enabled;
    SIPacket *packet;
    s64 now;
    s64 fire;

    packet = &Packet[chan];
    enabled = OSDisableInterrupts();
    if (packet->chan != -1 || Si.chan == chan) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    now = __OSGetSystemTime();
    if (delay == 0) {
        fire = now;
    } else {
        fire = XferTime[chan] + delay;
    }

    if (now < fire) {
        OSSetAlarm(&Alarm[chan], fire - now, AlarmHandler);
    } else if (__SITransfer(chan, output, outputBytes, input, inputBytes, callback)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }

    packet->chan = chan;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;
    OSRestoreInterrupts(enabled);
    return 1;
}

void __SIFixDeviceRef(void) { CmdFixDevice[0] = 0; }

static void CallTypeAndStatusCallback(s32 chan, u32 type);

static void GetTypeCallback(s32 chan, u32 error, OSContext *context) {
    u32 type;
    u32 id;
    u32 waiting;

    (void)context;
    Type[chan] &= ~0x80;
    Type[chan] |= error;
    TypeTime[chan] = __OSGetSystemTime();
    type = Type[chan];

    waiting = Waiting & (0x80000000 >> chan);
    Waiting &= ~(0x80000000 >> chan);

    if ((error & 0x0F) != 0 || (type & 0x18000000) != 0x08000000 ||
        !(type & 0x80000000) || (type & 0x04000000)) {
        OSSetWirelessID(chan, 0);
        CallTypeAndStatusCallback(chan, Type[chan]);
        return;
    }

    id = (u32)OSGetWirelessID(chan) << 8;
    if (waiting && (id & 0x00100000)) {
        CmdFixDevice[chan] = 0x4E100000 | (id & 0x00CFFF00);
        Type[chan] = 0x80;
        SITransfer(chan, &CmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
        return;
    }

    if (type & 0x00100000) {
        if ((id & 0x00CFFF00) != (type & 0x00CFFF00)) {
            if (!(id & 0x00100000)) {
                id = (type & 0x00CFFF00) | 0x00100000;
                OSSetWirelessID(chan, (u16)(id >> 8));
            }
            CmdFixDevice[chan] = 0x4E000000 | id;
            Type[chan] = 0x80;
            SITransfer(chan, &CmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
            return;
        }
    } else if (type & 0x40000000) {
        id = type & 0x00CFFF00;
        id |= 0x00100000;
        OSSetWirelessID(chan, (u16)(id >> 8));
        CmdFixDevice[chan] = 0x4E000000 | id;
        Type[chan] = 0x80;
        SITransfer(chan, &CmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
        return;
    } else {
        OSSetWirelessID(chan, 0);
    }

    CallTypeAndStatusCallback(chan, Type[chan]);
}

static void CallTypeAndStatusCallback(s32 chan, u32 type) {
    SITypeAndStatusCallback callback;
    s32 i;

    for (i = 0; i < 4; i++) {
        callback = TypeCallback[chan][i];
        if (callback) {
            TypeCallback[chan][i] = NULL;
            callback(chan, type);
        }
    }
}

u32 SIGetType(s32 chan) {
    static u32 cmdTypeAndStatus;
    s32 enabled;
    u32 type;
    s64 diff;

    enabled = OSDisableInterrupts();
    type = Type[chan];
    diff = __OSGetSystemTime() - TypeTime[chan];

    if (Si.poll & (0x80 >> chan)) {
        if (type != 0x08) {
            TypeTime[chan] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        }
        Type[chan] = 0x80;
        type = 0x80;
    } else if (diff <= OSMillisecondsToTicks(50) && type != 0x08) {
        OSRestoreInterrupts(enabled);
        return type;
    } else if (diff <= OSMillisecondsToTicks(75)) {
        Type[chan] = 0x80;
    } else {
        Type[chan] = 0x80;
        type = 0x80;
    }

    TypeTime[chan] = __OSGetSystemTime();
    SITransfer(chan, &cmdTypeAndStatus, 1, &Type[chan], 3, GetTypeCallback,
               OSMicrosecondsToTicks(65));
    OSRestoreInterrupts(enabled);
    return type;
}

u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback typeCallback) {
    s32 enabled;
    u32 type;
    s32 i;

    enabled = OSDisableInterrupts();
    type = SIGetType(chan);
    if (Type[chan] & 0x80) {
        for (i = 0; i < 4; i++) {
            if (TypeCallback[chan][i] == typeCallback) {
                break;
            }
            if (TypeCallback[chan][i] == NULL) {
                TypeCallback[chan][i] = typeCallback;
                break;
            }
        }
    } else {
        typeCallback(chan, type);
    }
    OSRestoreInterrupts(enabled);
    return type;
}
